/* Inverse of ccm1q_construct_73 (0040ed6a, the - operator), from its code:

     a = decay_operand(first); b = decay_operand(second);
     both pointers (compatible, 004871ea): the pointer difference: construct_75(
       construct_73(convert_for_address(a, I), convert_for_address(b, I)), sizeof *a as
       an I constant, 1) converted to DAT_004bdb04, I = integer_type_like(a, signed); two
       symbols of one entry first become their offsets (constants of kind 5);
     D = arithmetic_conversion_code(a, b) nonzero:
       construct_72(convert(a, D), make_negate(convert(b, D)));
     a pointer and b an integer:
       construct_72(a, make_negate(convert(b, integer_type_like(a, 1)))).

   In the arithmetic branch both operands of construct_72 are of kind D already: its own
   conversions keep them and make_binary_folded builds the ADD, so the ADD's children
   (inv_make_binary_folded) are convert(a, D) and the negation; make_negate of a kind-D operand
   neither promotes nor converts it.  inv_ccm1q_construct_73 returns the operand pairs: there,
   the sources of the first child's conversion to D (inv_backend_convert_expression_type_arithmetic) with the
   sources of the conversion to D of the kind-D operands the second child negates
   (inv_make_negate), whose usual arithmetic conversion is D; in the pointer branch, for
   each pointer split of construct_72 (inv_ccm1q_construct_72_pointer_split), the pointers with
   the sources of the conversion to I of the kind-I operands the integers negate.  The
   pointer difference (construct_75) is not inverted yet. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl arithmetic_conversion_code(const InvType *first, const InvType *second) __asm__("FUN_00487c47");
extern InvType *__cdecl integer_type_like(const InvType *type, int signed_requested) __asm__("FUN_0041fe5a");

/* the operands b (kind `target` after their conversion) that make_negate(convert(b,
   target)) maps to y: out[0..] appended, the new count returned */
static int negated_sources(const InvTree *y, int target, InvTree *out, int count, int max)
{
  static InvTree zs[64];
  int nz, z;
  if ( y->node[y->root].kind != target )
    return count;
  nz = inv_make_negate(y, zs, 64);
  for ( z = 0; z < nz && count < max; ++z )
    if ( zs[z].node[zs[z].root].kind == target )
      count += inv_backend_convert_expression_type_arithmetic(&zs[z], zs[z].root, target, out + count, max - count);
  return count;
}

static int add_pair(InvTree *firsts, InvTree *seconds, int count, int max, const InvTree *a, const InvTree *b)
{
  if ( count < max )
  {
    firsts[count] = *a;
    seconds[count] = *b;
    ++count;
  }
  return count;
}

int inv_ccm1q_construct_73(const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree lefts[4], rights[4], *as, *bs, pointers[8], *integers;
  if ( !as )
    as = inv_chain_trees(256), bs = inv_chain_trees(1024), integers = inv_chain_trees(1024);
  const InvTreeNode *n = &t->node[t->root];
  const InvType *d = inv_inst_kind_type(n->kind);
  int count = 0, pairs, p, na, nb, i, j;
  if ( n->opcode != OP_ADD )
    return 0;
  if ( d->derivation_count )
  {
    /* a pointer minus an integer */
    int split, r, np, ni, target = inv_inst_type_kind(integer_type_like(d, 1));
    for ( split = 0; (r = inv_ccm1q_construct_72_pointer_split(t, split, pointers, 8, &np, integers, 1024, &ni)) >= 0; ++split )
    {
      if ( !r )
        continue;
      nb = 0;
      for ( j = 0; j < ni; ++j )
        nb = negated_sources(&integers[j], target, bs, nb, 1024);
      for ( i = 0; i < np; ++i )
        if ( inv_inst_kind_type(pointers[i].node[pointers[i].root].kind)->derivation_count )
          for ( j = 0; j < nb; ++j )
            count = add_pair(firsts, seconds, count, max, &pointers[i], &bs[j]);
    }
    return count;
  }
  if ( !arithmetic_conversion_code(d, d) )
    return 0;
  pairs = inv_make_binary_folded(OP_ADD, t, lefts, rights, 4);
  for ( p = 0; p < pairs; ++p )
  {
    if ( lefts[p].node[lefts[p].root].kind != n->kind )
      continue;
    na = inv_backend_convert_expression_type_arithmetic(&lefts[p], lefts[p].root, n->kind, as, 256);
    nb = negated_sources(&rights[p], n->kind, bs, 0, 1024);
    for ( i = 0; i < na; ++i )
      for ( j = 0; j < nb; ++j )
        if ( arithmetic_conversion_code(inv_inst_kind_type(as[i].node[as[i].root].kind), inv_inst_kind_type(bs[j].node[bs[j].root].kind))
             == (d->kind_qualifiers & 0x2f) )
          count = add_pair(firsts, seconds, count, max, &as[i], &bs[j]);
  }
  return count;
}

/* The driver's inverse (batch 124), from its code: both operands decayed (decay_operand).
   Two pointers (header_is_pointer of each) of assignable types (types_assignable, else the
   "cannot subtract pointers to different types" message, a trap stub: -1) are subtracted as
   integers like the left's (integer_type_like, signed): references (12/13) of the same
   symbol become their offsets' constants first (normalize_constant of each, the offset at
   +0x20 its word: the symbol is overwritten: any), both are converted for address
   (convert_for_address), subtracted by the function's own call (its records inline) and
   divided exactly (ccm1q_construct_75, 1) by the pointee's size (backend_type_size_bytes,
   make_typed_constant), converted to pointer_difference_type.  Others with an arithmetic
   conversion code (arithmetic_conversion_code) add the left to the negated right
   (backend_convert_expression_type of the right, make_negate, of the left, then
   ccm1q_construct_72); a pointer less an integer (header_is_pointer again,
   ccm_header_is_integer) adds the pointer to the negated offset; another is the "invalid
   type for" message (a trap stub: -1).  So the trace, parsed once in the forward order
   (the inner subtraction recursively), gives the operands (inv_ccm1q_construct_73_member:
   1, or 0). */
extern unsigned int pointer_difference_type_73 __asm__("DAT_004bdb04");
static int subtraction_in_order(unsigned int first, unsigned int second, const InvDriverCall *calls, int count, int *at, unsigned int *value)
{
  const InvDriverCall *c = calls + *at;
  unsigned int left, right, code;
  int n = count - *at, k;
  if ( n < 3 || c[0].kind != INV_DRIVER_DECAY || c[0].a != first || c[1].kind != INV_DRIVER_DECAY || c[1].a != second || c[2].kind != INV_DRIVER_IS_POINTER
       || c[2].a != c[0].value )
    return 0;
  left = c[0].value, right = c[1].value, k = 3;
  if ( c[2].value )
  {
    if ( n < 4 || c[3].kind != INV_DRIVER_IS_POINTER || c[3].a != right )
      return 0;
    k = 4;
    if ( c[3].value )
    {
      unsigned int address_type, element_size_type, difference;
      if ( n < 6 || c[4].kind != INV_DRIVER_TYPES_ASSIGNABLE || c[4].a != left || c[4].b != right || c[4].c )
        return 0;
      if ( !c[4].value )
        return -1;
      if ( c[5].kind != INV_DRIVER_INTEGER_TYPE_LIKE || c[5].a != left || c[5].b != 1 )
        return 0;
      address_type = c[5].value, k = 6;
      if ( k < n && c[k].kind == INV_DRIVER_NORMALIZE )   /* (two references of one symbol: their offsets) */
      {
        if ( k + 1 >= n || c[k].a != left || c[k].d != c[k].e || c[k + 1].kind != INV_DRIVER_NORMALIZE || c[k + 1].a != right || c[k + 1].d != c[k + 1].e )
          return 0;
        k += 2;
      }
      if ( k + 4 > n || c[k].kind != INV_DRIVER_CONVERT_FOR_ADDRESS || c[k].a != left || c[k].b != address_type || c[k + 1].kind != INV_DRIVER_CONVERT_FOR_ADDRESS
           || c[k + 1].a != right || c[k + 1].b != address_type || c[k + 2].kind != INV_DRIVER_TYPE_SIZE || c[k + 3].kind != INV_DRIVER_TYPED_CONSTANT
           || c[k + 3].a != c[k + 2].value || c[k + 3].b != address_type )
        return 0;
      element_size_type = c[k + 3].value;
      *at += k + 4;
      if ( subtraction_in_order(c[k].value, c[k + 1].value, calls, count, at, &difference) != 1 )
        return 0;
      c = calls + *at, n = count - *at;
      if ( n < 2 || c[0].kind != INV_DRIVER_CONSTRUCT || c[0].a != 0x40e7e7 || c[0].b != difference || c[0].c != element_size_type || c[0].d != 1
           || c[1].kind != INV_DRIVER_CONVERT || c[1].a != c[0].value || c[1].b != pointer_difference_type_73 )
        return 0;
      *value = c[1].value, *at += 2;
      return 1;
    }
  }
  if ( k >= n || c[k].kind != INV_DRIVER_ARITH_CODE || c[k].a != left || c[k].b != right )
    return 0;
  code = c[k].value & 0xff, ++k;
  if ( code )
  {
    if ( k + 4 > n || c[k].kind != INV_DRIVER_CONVERT || c[k].a != right || (c[k].d & 0xffff) != code || c[k + 1].kind != INV_DRIVER_MAKE_NEGATE
         || c[k + 1].a != c[k].value || c[k + 2].kind != INV_DRIVER_CONVERT || c[k + 2].a != left || c[k + 2].b != c[k].b || c[k + 3].kind != INV_DRIVER_CONSTRUCT
         || c[k + 3].a != 0x40d422 || c[k + 3].b != c[k + 2].value || c[k + 3].c != c[k + 1].value || c[k + 3].d )
      return 0;
    *value = c[k + 3].value, *at += k + 4;
    return 1;
  }
  if ( k >= n || c[k].kind != INV_DRIVER_IS_POINTER || c[k].a != left )
    return 0;
  if ( !c[k++].value )
    return -1;
  if ( k >= n || c[k].kind != INV_DRIVER_IS_INTEGER || c[k].a != right )
    return 0;
  if ( !c[k++].value )
    return -1;
  if ( k + 4 > n || c[k].kind != INV_DRIVER_INTEGER_TYPE_LIKE || c[k].a != left || c[k].b != 1 || c[k + 1].kind != INV_DRIVER_CONVERT || c[k + 1].a != right
       || c[k + 1].b != c[k].value || c[k + 2].kind != INV_DRIVER_MAKE_NEGATE || c[k + 2].a != c[k + 1].value || c[k + 3].kind != INV_DRIVER_CONSTRUCT
       || c[k + 3].a != 0x40d422 || c[k + 3].b != left || c[k + 3].c != c[k + 2].value || c[k + 3].d )
    return 0;
  *value = c[k + 3].value, *at += k + 4;
  return 1;
}
int inv_ccm1q_construct_73_member(const void *first, const void *second, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int got;
  int at = 0, r = subtraction_in_order((unsigned int)first, (unsigned int)second, calls, count, &at, &got);
  return r < 0 ? -1 : r == 1 && at == count && got == (unsigned int)value;
}
