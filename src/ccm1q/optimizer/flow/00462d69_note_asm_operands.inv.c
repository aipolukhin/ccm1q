/* Inverse of note_asm_operands (00462d69), from its code: the current handle DAT_004b8790
   the context, its uses cleared (clear_use_list: each freed, pushed on the free list
   DAT_004b8794); along the operands (by word 0, the kind byte +6): 1 nothing, 2 its symbol
   (+8) flagged 0x800000 (+8) and, with the bits 3 at +9, its owner (variable_owner under
   flag 4) given its access kind (alias_access_kind) and the table DAT_004a4b70's pair
   (set_owner_access), and three notes without an expression (note_use_routing, _related,
   _multiplicity: the handle's use of the owner, made when missing from the free list,
   pushed on the context, its +0x20, +0x21, +0x24 one more, and a related index: the
   owner's related record for the handle, a live one reused or a new one, then live no
   more); another kind the template error; the value 0.  So a candidate before (the context's uses, the free list's first
   entries) is a member when the state now reads so: the context's uses one per symbol
   noted, in reverse order of their first operands, each its owner's (inv_variable_owner),
   its counts the symbol's operands, its indices that many distinct related records'
   of the handle now not live, made in turn from the freed uses (the last freed
   first) then the free list before, the free list now after them; the kinds and pairs so
   (inv_note_asm_operands_member: 1, or 0; -1 past the model's sizes). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *current_handle_asm_operands __asm__("DAT_004b8790");
extern unsigned int *rewrite_use_free_asm_operands __asm__("DAT_004b8794");
extern int access_pairs_asm_operands[42] __asm__("DAT_004a4b70");
extern int __cdecl backend_type_class_asm_operands(const void *header) __asm__("FUN_00486135");

#define SYMBOLS 1024
typedef struct { const unsigned int *symbol; int occurrences, first; const unsigned int *use; } Noted;
static Noted noted[SYMBOLS];

static int by_symbol(const void *a, const void *b)
{
  const unsigned int *x = ((const Noted *)a)->symbol, *y = ((const Noted *)b)->symbol;
  return x < y ? -1 : x > y;
}

static void no_free(void *node)
{
  (void)node;
}

static int kind_of(const unsigned char *symbol, int kind)
{
  InvValueSet classes;
  int bits;
  inv_alias_access_kind(kind, &bits, &classes);
  if ( bits == 0 ? (symbol[9] & 3) != 0 : bits == 1 ? !(symbol[9] & 1) : (symbol[9] & 3) != 2 )
    return 0;
  return inv_ccm_is_address_register_id_value_set_has(&classes, backend_type_class_asm_operands(symbol + 24));
}

/* the use's related indices (its chunks, made fresh: count in all): each a live-now (+0x14
   byte 0) related record's of the owner for the handle (its +0xc word, it), all distinct
   (each call reuses a live record or makes one: related_record_index) */
static int by_index(const void *a, const void *b)
{
  unsigned int x = *(const unsigned int *)a, y = *(const unsigned int *)b;
  return x < y ? -1 : x > y;
}

static int related_indices(const unsigned int *use, const unsigned char *owner, const void *context, int count)
{
  static unsigned int indices[4096];
  void *root = 0;
  const unsigned int *chunk, *record;
  int n = 0, j, result = 1;
  for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( n == 4096 )
        return -1;
      else
        indices[n++] = chunk[2 + j];
  if ( n != count )
    return 0;
  for ( j = 0; j < n && result == 1; ++j )
  {
    const unsigned int *const *found;
    for ( record = *(const unsigned int *const *)(owner + 0x50); record; record = (const unsigned int *)record[0] )
      if ( record[1] == indices[j] && !((const unsigned char *)record)[20] && record[3] == ((const unsigned int *)context)[3] && (const void *)record[4] == context )
        break;
    if ( !record || !(found = tsearch(&indices[j], &root, by_index)) )
      result = record ? -1 : 0;
    else if ( *found != &indices[j] )
      result = 0;
  }
  tdestroy(root, no_free);
  return result;
}

int inv_note_asm_operands_member(const void *context, const unsigned int *operands, int value, const InvAsmOperands *before)
{
  void *root = 0;
  const unsigned int *operand, *use;
  int n = 0, k, result = 1, listed = 0;
#define FAIL(v) return tdestroy(root, no_free), (v)
  if ( value || current_handle_asm_operands != context )
    return 0;
  /* the symbols noted, by their first operands */
  for ( operand = operands; operand; operand = (const unsigned int *)operand[0] )
  {
    int kind = ((const signed char *)operand)[6];
    const unsigned int *symbol = (const unsigned int *)operand[2];
    Noted *const *found;
    if ( kind == 1 )
      continue;
    if ( kind != 2 || !(symbol[2] & 0x800000) )
      FAIL(0);
    if ( !(((const unsigned char *)symbol)[9] & 3) )
      continue;
    if ( n == SYMBOLS )
      FAIL(-1);
    noted[n].symbol = symbol, noted[n].occurrences = 0, noted[n].first = n, noted[n].use = 0;
    if ( !(found = tsearch(&noted[n], &root, by_symbol)) )
      FAIL(-1);
    if ( *found == &noted[n] )
      ++n;
    ++(*found)->occurrences;
  }
  /* the context's uses: in reverse order of the first operands, each a noted symbol's */
  for ( use = ((const unsigned int *const *)context)[7], k = n - 1; use; use = (const unsigned int *)use[0], --k, ++listed )
  {
    const unsigned char *owner = (const unsigned char *)use[4];
    const InvNode *expression = owner ? (const InvNode *)((const unsigned int *)owner)[3] : 0;
    if ( k < 0 || use[3] || !expression || expression->opcode_0a != 9 || expression->left_1c != (unsigned int)noted[k].symbol )
      FAIL(0);
    noted[k].use = use;
  }
  if ( listed != n )
    FAIL(0);
  for ( k = 0; k < n && result == 1; ++k )
  {
    const unsigned char *use_bytes = (const unsigned char *)noted[k].use, *owner = (const unsigned char *)noted[k].use[4];
    int kind = (signed char)owner[48], count = noted[k].occurrences;
    if ( !inv_variable_owner(4, noted[k].symbol, (const unsigned int *)owner) || kind < 0 || kind > 20 || !kind_of((const unsigned char *)noted[k].symbol, kind)
         || inv_set_owner_access(owner, kind, (const unsigned int *)&access_pairs_asm_operands[2 * kind], 0, 0) != 1 )
      result = 0;
    else if ( use_bytes[0x20] != (unsigned char)count || use_bytes[0x21] != (unsigned char)count || use_bytes[0x24] != (unsigned char)count || noted[k].use[2]
              || (result = related_indices(noted[k].use, owner, context, count)) != 1 )
      result = result < 0 ? result : 0;
  }
  if ( result != 1 )
    FAIL(result);
  /* the uses made in turn from the freed ones (the last freed first), then the free list
     before; the free list now after them */
  {
    /* F: the freed uses (the last freed first), then the free list before; the k-th use
       made F's k-th, the free list now F's n-th (past a complete F: none) */
    int freed = before->use_count, known = freed + before->free_count;
    const unsigned int *head = rewrite_use_free_asm_operands;
#define F_AT(i) ((i) < freed ? before->uses[freed - 1 - (i)] : before->free[(i) - freed])
    for ( k = 0; k < n && k < known; ++k )
      if ( noted[k].use != F_AT(k) )
        FAIL(0);
    if ( n < known ? head != F_AT(n) : before->free_complete && head )
      FAIL(0);
#undef F_AT
  }
  FAIL(1);
#undef FAIL
}
