/* Inverse of decay_operand (004899a0), from its code:

     if type_base_code(a) is 768 (array) or 512 (function):
       a = take_address(a)          0048ae77: an INDIRECT's address node itself (the
                                    variable it names marked addressed: entry +8 |= 0x400)
       if 768: v3 = base_step(base_step(type of a)); a's type = pointer to v3 (00486adc)

   So a decayed array is its address node retyped from Pa (a pointer to the array) to a
   pointer to the element.  00486adc writes the inline form {k, c + 1, -4, v3's table}
   unless v3 has derivations (or is a struct/union) at a nonzero index: then a fresh
   table.  base_step keeps the table and moves the index (index + 1, or 0 from an
   inline derivation), so v3's index is at least 1 and the inline form needs v3 without
   derivations and not a struct/union: the result {k, 1, -4, T}.

   inv_decay_operand returns the operands decay_operand maps to `t`: t itself (a pointer:
   base code 256, returned unchanged), and for a result {k, 1, -4, T} (k not a
   struct/union) the array INDIRECT(A, t retyped to Pa) with Pa = {k, 2, -4, T} (an inline
   pointer: what 00486adc and the front end's address builders make), A = base_step(Pa)
   = {k, 1, 0, T} (make_indirection's type) when T[0] is an array derivation (kind 3; T
   probed first: it may be the uninitialized table word of a pointer to a basic type).
   Not yet inverted: Pa declared with a table pointer (index >= 0: a pointer-to-array
   declaration, the table's length not in the type) and fresh-table results (arrays of
   structs, arrays of arrays); functions (512) decay to the same kind and need the
   address's own type. */
#include "ccm1q_raw.h"
#include "inverse.h"

int pipe(int fds[2]);
int write(int fd, const void *buffer, unsigned int size);
int read(int fd, void *buffer, unsigned int size);

/* whether `size` bytes at p can be read: a write of them into a pipe fails (EFAULT)
   instead of faulting.  The table word of an inline pointer to a basic type is the
   uninitialized word of the pointee's type (make_pointer_type copies it; the compiler
   never reads it), so it is probed before it is read. */
int inv_decay_operand_readable(const void *p, unsigned int size)
{
  static int fds[2] = {-1, -1};
  char sink[64];
  int ok;
  if ( fds[0] < 0 && pipe(fds) != 0 )
    return 0;
  if ( size > sizeof(sink) )
    return 0;
  ok = write(fds[1], p, size) == (int)size;
  if ( ok )
    read(fds[0], sink, size);
  return ok;
}

static int array_read(const InvTree *t, int kind, InvTree *out);

int inv_decay_operand(const InvTree *t, InvTree *out, int max)
{
  const int *members;
  int count = 0, nm = inv_inst_kind_set_members(t->node[t->root].kind, &members), i, own[256];
  if ( max < 1 )
    return 0;
  out[count++] = *t;
  /* a root kind set: each kind that is the decayed form of an array */
  for ( i = 0; i < nm && i < 256; ++i )
    own[i] = members[i];
  for ( i = 0; i < nm && i < 256 && count < max; ++i )
    if ( !inv_kind_family(own[i]) )
      count += array_read(t, own[i], &out[count]);
  return count;
}

/* the array read INDIRECT(A, t retyped to Pa) decay_operand maps to t of kind `kind`
   (1, or 0 if kind is not the decayed form of an array) */
static int array_read(const InvTree *t, int kind, InvTree *out)
{
  const InvType *d = inv_inst_kind_type(kind);
  int count = 0, code = d->kind_qualifiers & 0xf;
  if ( d->derivation_count == 1 && d->derivation_index == -4 && d->derivation_table
       && !(code >= 9 && code <= 12) && inv_decay_operand_readable(d->derivation_table, 4) && *(const int *)d->derivation_table == 3 )
  {
    InvType pointer = *d, array = *d;
    int pk, ak;
    InvTree a;
    pointer.derivation_count = 2;              /* Pa: {k, 2, -4, T} */
    array.derivation_index = 0;                /* A = base_step(Pa): {k, 1, 0, T} */
    pk = inv_inst_type_kind(&pointer);
    ak = inv_inst_type_kind(&array);
    if ( pk >= 0 && ak >= 0 )
    {
      a = *t;
      a.node[a.root].kind = pk;
      a.root = inv_inst_tree_add(&a, OP_INDIRECT, ak, 0, a.root, -1);
      if ( a.root >= 0 )
        out[count++] = a;
    }
  }
  return count;
}

/* The node inverse of decay_operand (the layered inversion), from its code: an operand of base code 768 (an
   array) or 512 (a function) becomes take_address of it; for an array that result's type
   is then made the pointer (make_pointer_type) to two base steps of its own type (the
   element); another operand is given back (the opt_50 dialect first calls 0042e626, not
   in the build: -1).  So a result gives the ways (bits):
   1  the operand itself (its base code neither);
   2  a function operand: the indirection of the result (take_address's way 4; the
      indirection's fields and function type lost);
   4  a function operand not an indirection: the result the constant 0 (a message);
   8  an array operand: the indirection of the result (way 4), the result's type before:
      two base steps of it give the element, *element (inv_make_pointer_type of the
      result's type; the type's first two derivations lost, its kind the element's, two
      derivations more);
   16 an array operand not an indirection: the constant 0 (its node as make_int_constant
      leaves it but the type) whose type became the pointer to two base steps of kind 4
      without derivations (*element: kind 4, 254 derivations).
   *operand the result for way 1. */
extern char opt_50_dialect_decay __asm__("DAT_004be690");
extern int __cdecl type_base_code_decay(const void *operand) __asm__("FUN_0048593d");

int inv_decay_operand_node(InvNode *result, unsigned int *operand, InvPointerTypeSource *element)
{
  int ways = 0, code, address, value;
  InvNode untyped;
  unsigned int left;
  if ( opt_50_dialect_decay )
    return -1;
  code = type_base_code_decay(result);
  if ( code != 768 && code != 512 )
    ways |= 1, *operand = (unsigned int)result;
  if ( (address = inv_take_address(result, &left)) < 0 )
    return -1;
  if ( address & 4 )
    ways |= 2;
  if ( address & 1 )
    ways |= 4;
  if ( inv_make_pointer_type(&result->type, element) )
  {
    /* the element: two base steps of a type (index 1 or more, or 0 by the short's wrap;
       an inline element only at -32768) */
    int form_ok = element->form != 1 || element->index == -32768;
    if ( (address & 4) && form_ok )
      ways |= 8;
    untyped = *result, untyped.type.kind_qualifiers = 4, untyped.type.derivation_count = 0;
    if ( inv_make_int_constant(&untyped, &value) && !value && (element->kind_qualifiers == 4 && element->derivation_count == 254) )
      ways |= 16;
  }
  return ways;
}

/* The kind decay_operand gives an array's address (the generating direction: a symbol's address, inv_gen_to_tree), from
   its code: `declared` the array's declared type {k, c, i, T} (its first derivation an array, kind 3); take_address
   0048ae77 makes the pointer to it, two base steps (00486a80) the element E = {k, c - 1, i + 1, T} and
   make_pointer_type 00486adc the pointer to E: the inline form {k, 1, -4, T} when E has no derivations and is no
   struct or union (its table not read), else a fresh table of the pointer and E's entries (T's from i + 1 on), read
   alike in place as {k, c, -4, T + i + 1} (derivation_kind_at 0048572d reads an inline header's depth d at the table's
   entry d - 1, the base after them).  -1 when `declared` is no array.  O(1) */
int inv_decay_operand_kind(const InvType *declared)
{
  InvType p = *declared;
  int code = declared->kind_qualifiers & 0x0f;
  if ( !declared->derivation_count || declared->derivation_index < 0 || !declared->derivation_table
       || ((const int *)declared->derivation_table)[2 * declared->derivation_index] != 3 )
    return -1;
  p.derivation_index = -4;
  if ( declared->derivation_count > 1 || (code >= 9 && code <= 12) )
    p.derivation_table = (int *)declared->derivation_table + 2 * (declared->derivation_index + 1);
  return inv_inst_type_kind(&p);
}
