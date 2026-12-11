/* Inverse of weighted_cost (0040470d), from its code: with opt_25 positive the scale's first
   (1 without scales) times the coefficient's first, zero its second times the second,
   negative second * c2 + first * c1 * opt_0c (mod 2^32).  So for the coefficients a value
   gives the scales: one factor f with f * c = value (mod 2^32): its solutions are those
   of f * (c / 2^k) = value / 2^k (mod 2^(32-k)), k the trailing zeros of c (none unless
   value has them), f0 by the odd part's inverse (Newton's iteration), any of the 2^k
   multiples of 2^(32-k) more (inv_weighted_cost_factor); for the negative case the second
   given the first the same way.  (No scales: the factor 1.) */
#include "ccm1q_raw.h"
#include "inverse.h"

extern signed char opt_25_cost __asm__("DAT_004be665");
extern short opt_0c_cost __asm__("DAT_004be64c");

/* f * c = v (mod 2^32): *f0 and the step 2^(32-k) (*step 0: every f for c = 0 and v = 0); 0 for none */
int inv_weighted_cost_factor(unsigned int c, unsigned int v, unsigned int *f0, unsigned int *step)
{
  unsigned int k, odd, inverse, k2;
  if ( !c )
    return v ? 0 : (*f0 = 0, *step = 1, 1);
  k = (unsigned int)__builtin_ctz(c);
  if ( v & ((1u << k) - 1) )
    return 0;
  odd = c >> k, inverse = odd;
  for ( k2 = 0; k2 < 5; ++k2 )
    inverse *= 2 - odd * inverse;   /* (Newton's iteration: 3, 6, 12, 24, 48 bits) */
  *f0 = ((v >> k) * inverse) & (k ? (1u << (32 - k)) - 1 : 0xffffffffu);
  *step = k ? 1u << (32 - k) : 0;
  return 1;
}

int inv_weighted_cost_holds(const int *scales, const int *coefficients, int value)
{
  int first = scales ? scales[0] : 1, second = scales ? scales[1] : 1, got;
  if ( opt_25_cost > 0 )
    got = first * coefficients[0];
  else if ( !opt_25_cost )
    got = second * coefficients[1];
  else
    got = (int)((unsigned int)second * (unsigned int)coefficients[1] + (unsigned int)first * (unsigned int)coefficients[0] * (unsigned short)opt_0c_cost);
  return got == value;
}
