/* Inverse of scale_by_power_of_ten (00493598), from its code: an exponent of 608 or more is
   0 (nothing changed); else the double multiplied (or divided, for a3) in place by 10^304
   when the exponent is above 304 (it then less 304), by 10^(its low 4 bits) when they are
   not 0, by 10^(16 * its next 5 bits) when they are not 0 (ccm_multiply_fp /
   ccm_divide_fp); the value 1.  So the trace (each operation with the double's words before
   it) holds the steps the exponent asks for in order, each before a preimage of its result
   (the next one's before, or the double now): the multiply's inverse gives the other
   operand's boxes for the power, the divide's the divisor's for the before as numerator
   (inv_scale_by_power_of_ten_member: 1 with the words before the first step (or now) in
   before[2], 0 not; -1 in divide64's overflow domain). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int powers_of_ten_base_scale[] __asm__("DAT_004a0190");
extern unsigned int powers_of_ten_16_base_scale[] __asm__("DAT_004a0208");
extern unsigned int double_1e304_scale[2] __asm__("DAT_004a02a0");
static int step_holds(int divide, const unsigned int *before, const unsigned int *power, const unsigned int *after)
{
  InvFpBox boxes[16];
  int n, k, overflow_any = 0;
  if ( divide )
  {
    n = inv_ccm_divide_fp(after, before, boxes, 16, &overflow_any);   /* (the divisor's boxes for that numerator) */
    for ( k = 0; k < n; ++k )
      if ( inv_ccm_multiply_fp_box_holds(&boxes[k], power) )
        return 1;
    return overflow_any ? -1 : 0;
  }
  n = inv_ccm_multiply_fp(after, power, boxes, 16);   /* (the other operand's boxes for the power) */
  for ( k = 0; k < n; ++k )
    if ( inv_ccm_multiply_fp_box_holds(&boxes[k], before) )
      return 1;
  return 0;
}
int inv_scale_by_power_of_ten_member(const unsigned int *value_words, int exponent, int divide, int value, const InvDriverCall *calls, int count,
                                     unsigned int *before)
{
  const unsigned int *powers[3];
  int steps = 0, k, r;
  before[0] = value_words[0], before[1] = value_words[1];
  if ( exponent >= 608 )
    return count == 0 && value == 0;
  if ( exponent > 304 )
    exponent -= 304, powers[steps++] = double_1e304_scale;
  if ( exponent & 15 )
    powers[steps++] = powers_of_ten_base_scale + 2 * (exponent & 15);
  if ( (exponent >> 4) & 31 )
    powers[steps++] = powers_of_ten_16_base_scale + 2 * ((exponent >> 4) & 31);
  if ( count != steps || value != 1 )
    return 0;
  for ( k = 0; k < steps; ++k )
  {
    const InvDriverCall *c = &calls[k];
    unsigned int was[2] = {c->d, c->e};
    const unsigned int *after = k + 1 < steps ? (const unsigned int *)&calls[k + 1].d : value_words;
    unsigned int next[2];
    if ( c->kind != (divide ? INV_DRIVER_FP_DIVIDE : INV_DRIVER_FP_MULTIPLY) || c->a != (unsigned int)value_words || c->b != (unsigned int)value_words
         || c->c != (unsigned int)powers[k] )
      return 0;
    if ( k + 1 < steps )
      next[0] = calls[k + 1].d, next[1] = calls[k + 1].e, after = next;
    if ( (r = step_holds(divide, was, powers[k], after)) != 1 )
      return r;
  }
  if ( steps )
    before[0] = calls[0].d, before[1] = calls[0].e;
  return 1;
}
