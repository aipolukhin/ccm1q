/* Inverse of ccm1q_construct_75 (0040e7e7, /), from its code (node_construct passes the
   exact flag 0, the pointer difference 1):

     a = decay_operand(first); b = decay_operand(second); D = arithmetic_conversion_code;
     a' = convert(a, D), b' = convert(b, D);
     both constants: folded; b' a constant: 0 an error, 1 gives a', a power of two with D
       unsigned, a unsigned or the exact flag: construct_81_82(>>, a', log2);
     else make_node(DIV 75, a', b', D).

   inv_ccm1q_construct_75 returns, for a DIV node, the sources of the children's conversions
   to D (inv_ccm1q_construct_72_arithmetic_pairs) that no earlier branch takes. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int *__cdecl power_of_two(int value) __asm__("FUN_0048ff80");

static int plain_constant(const InvTreeNode *n)
{
  return n->opcode == OP_CONST && !(n->flags & 8);
}

/* the divisor a', b' takes no shift: a power-of-two divisor needs a signed dividend */
static int divides(const InvTree *a, const InvTree *b, const void *context)
{
  (void)b;
  (void)context;
  return !(inv_inst_kind_type(a->node[a->root].kind)->kind_qualifiers & 0x20);
}

int inv_ccm1q_construct_75(const InvTree *t, int exact, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree lefts[1], rights[1];
  const InvTreeNode *n = &t->node[t->root];
  const InvType *d = inv_inst_kind_type(n->kind);
  int (*accept)(const InvTree *, const InvTree *, const void *) = 0;
  if ( n->opcode != OP_DIV || n->left < 0 || n->right < 0 || d->derivation_count )
    return 0;
  if ( t->node[n->left].kind != n->kind || t->node[n->right].kind != n->kind )
    return 0;
  if ( plain_constant(&t->node[n->left]) && plain_constant(&t->node[n->right]) )
    return 0;              /* folded */
  if ( plain_constant(&t->node[n->right]) && (inv_inst_kind_type(n->kind)->kind_qualifiers & 0xf) >= 2 && (inv_inst_kind_type(n->kind)->kind_qualifiers & 0xf) <= 5 )
  {
    int c = t->node[n->right].value, *p;
    if ( c == 0 || c == 1 )
      return 0;            /* an error; a' itself */
    p = power_of_two(c);
    if ( !p[0] && !p[1] )
    {
      if ( (d->kind_qualifiers & 0x20) || exact )
        return 0;          /* an unsigned D (or the exact flag) shifts */
      accept = divides;    /* so does an unsigned dividend */
    }
  }
  inv_make_binary_folded_subtree(t, n->left, &lefts[0]);
  inv_make_binary_folded_subtree(t, n->right, &rights[0]);
  return inv_ccm1q_construct_72_arithmetic_pairs(lefts, rights, 1, n->kind, firsts, seconds, max, accept, 0);
}

/* The driver's inverse (batch 124), from its code: both operands decayed (decay_operand),
   their arithmetic conversion code (arithmetic_conversion_code; 0 gives the "invalid type
   for" message, a trap stub: -1), both converted to it (backend_convert_expression_type).
   Two unflagged constants are folded: an integer kind (ccm_header_is_integer of the common
   type) by the quotient (unsigned for an unsigned kind), another by ccm_divide_fp after a
   nonzero divisor test (nonzero); a zero divisor is the "cannot divide by zero" message (a
   trap stub: -1); then normalized (normalize_constant), the value the dividend.  An
   unflagged constant divisor alone: of an integer kind, 1 gives the dividend, a power of two
   (power_of_two: exact) with an unsigned kind (common or dividend's) or exact division the
   shift right by its exponent (make_int_constant, ccm1q_construct_81_82 with 81); else the
   node 0x4b (make_node).  So the trace gives the operands (inv_ccm1q_construct_75_member:
   1, or 0). */
static int unflagged_constant_75(const InvDriverCall *conversion)
{
  return conversion->e >> 16 == 8 && !(conversion->e & 8);
}
int inv_ccm1q_construct_75_member(const void *dividend_operand, const void *divisor_operand, int exact_division, const void *value, const InvDriverCall *calls,
                                  int count)
{
  unsigned int dividend, divisor, code, dividend_kind, common, quotient;
  const InvDriverCall *converted_dividend, *converted_divisor, *test;
  int k;
  if ( count < 3 || calls[0].kind != INV_DRIVER_DECAY || calls[0].a != (unsigned int)dividend_operand || calls[1].kind != INV_DRIVER_DECAY
       || calls[1].a != (unsigned int)divisor_operand || calls[2].kind != INV_DRIVER_ARITH_CODE )
    return 0;
  dividend = calls[0].value, divisor = calls[1].value, code = calls[2].value & 0xff, dividend_kind = calls[2].c & 0xff;
  if ( calls[2].a != dividend || calls[2].b != divisor )
    return 0;
  if ( !code )
    return -1;
  converted_dividend = &calls[3], converted_divisor = &calls[4];
  if ( count < 5 || converted_dividend->kind != INV_DRIVER_CONVERT || converted_dividend->a != dividend || (converted_dividend->d & 0xffff) != code
       || converted_divisor->kind != INV_DRIVER_CONVERT || converted_divisor->a != divisor || converted_divisor->b != converted_dividend->b )
    return 0;
  common = converted_dividend->b, k = 5;
  if ( !unflagged_constant_75(converted_divisor) )
    goto node;
  if ( count < 6 || calls[5].kind != INV_DRIVER_IS_INTEGER || calls[5].a != common )
    return 0;
  test = &calls[5], k = 6;
  if ( unflagged_constant_75(converted_dividend) )
  {
    if ( test->value )
    {
      if ( !converted_divisor->out )
        return -1;
      quotient = code & 0x20 ? converted_dividend->out / converted_divisor->out
                             : (unsigned int)((int)converted_dividend->out / (int)converted_divisor->out);
      return count == 7 && calls[6].kind == INV_DRIVER_NORMALIZE && calls[6].a == converted_dividend->value && calls[6].d == quotient
             && (unsigned int)value == converted_dividend->value;
    }
    if ( count < 7 || calls[6].kind != INV_DRIVER_NONZERO || calls[6].a != converted_divisor->value + 28 )
      return 0;
    if ( !calls[6].value )
      return -1;
    return count == 9 && calls[7].kind == INV_DRIVER_FP_DIVIDE && calls[7].a == converted_dividend->value + 28 && calls[7].b == converted_dividend->value + 28
           && calls[7].c == converted_divisor->value + 28 && calls[8].kind == INV_DRIVER_NORMALIZE && calls[8].a == converted_dividend->value
           && (unsigned int)value == converted_dividend->value;
  }
  if ( test->value )
  {
    unsigned int divisor_value = converted_divisor->out;
    if ( !divisor_value )
      return -1;
    if ( divisor_value == 1 )
      return count == 6 && (unsigned int)value == converted_dividend->value;
    if ( (code & 0x20) || (dividend_kind & 0x20) || exact_division )
    {
      if ( count < 7 || calls[6].kind != INV_DRIVER_POWER_OF_TWO || calls[6].a != divisor_value )
        return 0;
      k = 7;
      if ( !calls[6].c && !calls[6].d )   /* (an exact power: the shift) */
        return count == 9 && calls[7].kind == INV_DRIVER_INT_CONSTANT && calls[7].a == calls[6].out && calls[8].kind == INV_DRIVER_CONSTRUCT
               && calls[8].a == 0x40d1b4 && calls[8].b == 81 && calls[8].c == converted_dividend->value && calls[8].d == calls[7].value
               && calls[8].value == (unsigned int)value;
    }
  }
  else
  {
    if ( count < 7 || calls[6].kind != INV_DRIVER_NONZERO || calls[6].a != converted_divisor->value + 28 )
      return 0;
    if ( !calls[6].value )
      return -1;
    k = 7;
  }
node:
  return count == k + 1 && calls[k].kind == INV_DRIVER_MAKE_NODE && calls[k].a == 0x4b && calls[k].b == converted_dividend->value
         && calls[k].c == converted_divisor->value && calls[k].d == common && calls[k].value == (unsigned int)value;
}
