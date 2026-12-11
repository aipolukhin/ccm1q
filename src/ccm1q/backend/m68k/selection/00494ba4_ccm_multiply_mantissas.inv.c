/* Inverse of ccm_multiply_mantissas (00494ba4), from its code: the four 32-bit partial
   products (multiply32) of x (*a3:*a4) and y (*a5:*a6), the middle words summed with their
   carries (add32_carry) into the high 64 bits of the 128-bit product (*a1:*a2, their words
   before lost); the value the last carry (0: the high half fits).  So for the high half H
   and x the y giving it are the interval [ceil(H 2^64 / x), floor(((H + 1) 2^64 - 1) / x)]
   (128-bit by 64-bit long division; empty unless H < x); for x = 0 every y when H = 0.
   The interval's bounds, 1, or 0 when no y gives H (or the value is not 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

/* (high:low) / divisor for high < divisor: the quotient (64 bits), the remainder */
static unsigned long long divide_128(unsigned long long high, unsigned long long low, unsigned long long divisor, unsigned long long *remainder)
{
  unsigned long long quotient = 0;
  int k;
  for ( k = 0; k < 64; ++k )
  {
    int top = (int)(high >> 63);
    high = high << 1 | low >> 63, low <<= 1, quotient <<= 1;
    if ( top || high >= divisor )
      high -= divisor, quotient |= 1;
  }
  *remainder = high;
  return quotient;
}

int inv_ccm_multiply_mantissas(unsigned int high_hi, unsigned int high_lo, unsigned int x_hi, unsigned int x_lo, int value, unsigned long long *y_low,
                               unsigned long long *y_high)
{
  unsigned long long h = (unsigned long long)high_hi << 32 | high_lo, x = (unsigned long long)x_hi << 32 | x_lo, r;
  if ( value )
    return 0;
  if ( !x )
  {
    *y_low = 0, *y_high = ~0ull;
    return !h;
  }
  if ( h >= x )
    return 0;
  *y_low = divide_128(h, 0, x, &r);
  if ( r && !++*y_low )
    return 0;   /* (the ceiling 2^64: no y) */
  *y_high = divide_128(h, ~0ull, x, &r);
  return *y_low <= *y_high;
}
