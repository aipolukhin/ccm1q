/* Inverse of ccm1q_construct_80 (0040eafb, %), from its code:

     a, b decayed, both integers; D = arithmetic_conversion_code; a' = convert(a, D),
     b' = convert(b, D);
     b' a constant: 0 an error, 1 the comma (a', 0); a power of two with D or a unsigned:
       make_binary_converted(&, a', 2^k - 1);
     both constants: folded; else make_node(MOD 80, a', b', D).

   inv_ccm1q_construct_80 returns, for a MOD node, the sources of the children's conversions to
   D (inv_ccm1q_construct_72_arithmetic_pairs) that no earlier branch takes. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int *__cdecl power_of_two(int value) __asm__("FUN_0048ff80");

static int plain_constant(const InvTreeNode *n)
{
  return n->opcode == OP_CONST && !(n->flags & 8);
}

static int signed_dividend(const InvTree *a, const InvTree *b, const void *context)
{
  (void)b;
  (void)context;
  return !(inv_inst_kind_type(a->node[a->root].kind)->kind_qualifiers & 0x20);
}

static int integer_operands(const InvTree *a, const InvTree *b, const void *context)
{
  int ka = inv_inst_kind_type(a->node[a->root].kind)->kind_qualifiers & 0xf, kb = inv_inst_kind_type(b->node[b->root].kind)->kind_qualifiers & 0xf;
  if ( context && !signed_dividend(a, b, 0) )
    return 0;
  return ka >= 2 && ka <= 5 && kb >= 2 && kb <= 5;
}

int inv_ccm1q_construct_80(const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree lefts[1], rights[1];
  static const int need_signed = 1;
  const InvTreeNode *n = &t->node[t->root];
  const InvType *d = inv_inst_kind_type(n->kind);
  const void *context = 0;
  if ( n->opcode != OP_MOD || n->left < 0 || n->right < 0 || d->derivation_count )
    return 0;
  if ( t->node[n->left].kind != n->kind || t->node[n->right].kind != n->kind )
    return 0;
  if ( plain_constant(&t->node[n->left]) && plain_constant(&t->node[n->right]) )
    return 0;              /* folded */
  if ( plain_constant(&t->node[n->right]) )
  {
    int c = t->node[n->right].value, *p;
    if ( c == 0 || c == 1 )
      return 0;            /* an error; the comma */
    p = power_of_two(c);
    if ( !p[0] && !p[1] )
    {
      if ( d->kind_qualifiers & 0x20 )
        return 0;          /* an unsigned D masks */
      context = &need_signed;   /* so does an unsigned dividend */
    }
  }
  inv_make_binary_folded_subtree(t, n->left, &lefts[0]);
  inv_make_binary_folded_subtree(t, n->right, &rights[0]);
  return inv_ccm1q_construct_72_arithmetic_pairs(lefts, rights, 1, n->kind, firsts, seconds, max, integer_operands, context);
}

/* The driver's inverse (batch 124), from its code: both operands
   decayed (decay_operand) integers (ccm_header_is_integer of each; else the "invalid type
   for" message, a trap stub: -1), converted to their arithmetic conversion code
   (arithmetic_conversion_code; backend_convert_expression_type of the dividend, then the
   divisor).  An unflagged constant divisor: 0 is the "cannot divide by zero" message (a trap
   stub: -1); 1 gives the dividend compared with a converted 0 (make_int_constant,
   ccm1q_construct_49_50 with 49); with an unsigned kind (the common or the dividend's) a
   power of two (power_of_two: an exact one) gives the dividend and-ed with the power less
   one (make_typed_constant, make_binary_converted 83).  Otherwise two unflagged constants are
   folded (the remainder, unsigned for an unsigned common kind) and normalized
   (normalize_constant), the value the dividend node; others the node 0x50 (make_node).  So
   the trace (the decays, the tests, the code with the kinds at its entry, the conversions'
   records with their results' opcodes, flags and words, the power's words, the closing
   calls) gives the operands (inv_ccm1q_construct_80_member: 1, or 0). */
static int unflagged_constant_member(const InvDriverCall *conversion)
{
  return conversion->e >> 16 == 8 && !(conversion->e & 8);
}
int inv_ccm1q_construct_80_member(const void *dividend_operand, const void *divisor_operand, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int dividend, divisor, code, dividend_kind, remainder;
  const InvDriverCall *converted_dividend, *converted_divisor;
  int k;
  if ( count < 4 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)dividend_operand || calls[1].kind != INV_DRIVER_DECAY
       || calls[1].a != (unsigned int)divisor_operand || calls[2].kind != INV_DRIVER_IS_INTEGER )
    return 0;
  dividend = calls[0].value, divisor = calls[1].value;
  if ( calls[2].a != dividend )
    return 0;
  if ( !calls[2].value )
    return -1;
  if ( calls[3].kind != INV_DRIVER_IS_INTEGER || calls[3].a != divisor )
    return 0;
  if ( !calls[3].value )
    return -1;
  if ( count < 7 || calls[4].kind != INV_DRIVER_ARITH_CODE || calls[4].a != dividend || calls[4].b != divisor )
    return 0;
  code = calls[4].value & 0xff, dividend_kind = calls[4].c & 0xff, converted_dividend = &calls[5], converted_divisor = &calls[6];
  if ( converted_dividend->kind != INV_DRIVER_CONVERT || converted_dividend->a != dividend || (converted_dividend->d & 0xffff) != code
       || converted_divisor->kind != INV_DRIVER_CONVERT || converted_divisor->a != divisor || converted_divisor->b != converted_dividend->b )
    return 0;
  k = 7;
  if ( unflagged_constant_member(converted_divisor) )
  {
    unsigned int divisor_value = converted_divisor->out;
    if ( !divisor_value )
      return -1;
    if ( divisor_value == 1 )
      return count == 10 && calls[7].kind == INV_DRIVER_INT_CONSTANT && !calls[7].a && calls[8].kind == INV_DRIVER_CONVERT && calls[8].a == calls[7].value
             && calls[8].b == converted_dividend->b && calls[9].kind == INV_DRIVER_CONSTRUCT && calls[9].a == 0x40d010 && calls[9].b == 49
             && calls[9].c == converted_dividend->value && calls[9].d == calls[8].value && calls[9].value == (unsigned int)value;
    if ( (code & 0x20) || (dividend_kind & 0x20) )
    {
      if ( count < 8 || calls[7].kind != INV_DRIVER_POWER_OF_TWO || calls[7].a != divisor_value )
        return 0;
      k = 8;
      if ( !calls[7].c && !calls[7].d )   /* (an exact power: the mask) */
        return count == 10 && calls[8].kind == INV_DRIVER_TYPED_CONSTANT && calls[8].a == calls[7].e - 1 && calls[8].b == converted_dividend->b
               && calls[9].kind == INV_DRIVER_BINARY_CONVERTED && calls[9].a == 83 && calls[9].b == converted_dividend->value && calls[9].c == calls[8].value
               && calls[9].value == (unsigned int)value;
    }
  }
  if ( !unflagged_constant_member(converted_dividend) || !unflagged_constant_member(converted_divisor) )
    return count == k + 1 && calls[k].kind == INV_DRIVER_MAKE_NODE && calls[k].a == 0x50 && calls[k].b == converted_dividend->value
           && calls[k].c == converted_divisor->value && calls[k].d == converted_dividend->b && calls[k].value == (unsigned int)value;
  remainder = code & 0x20 ? converted_dividend->out % converted_divisor->out : (unsigned int)((int)converted_dividend->out % (int)converted_divisor->out);
  return count == k + 1 && calls[k].kind == INV_DRIVER_NORMALIZE && calls[k].a == converted_dividend->value && calls[k].d == remainder
         && (unsigned int)value == converted_dividend->value;
}
