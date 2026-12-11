/* Inverse of ccm_compare_fp (0048fbc8), from its code: 2 when either double is a NaN;
   with different signs 0 when both mantissas are 0 (zeros and infinities alike), else
   b's sign less a's; with the same sign 0 for two infinities or two zeros, else the
   direction (1, -1 for negatives) times the order of the magnitudes (infinity, zero,
   exponent, hi, lo: the magnitude bits' order).  So for b and a value the doubles a are a
   few intervals of a signed key (the magnitude bits, -(magnitude + 1) for a negative
   sign): their number (up to 4; -1: every double, b a NaN; -2: the NaNs). */
#include "ccm1q_raw.h"
#include "inverse.h"

long long inv_ccm_compare_fp_order_key(const unsigned int *words, int *nan)
{
  unsigned long long magnitude = (unsigned long long)(words[0] & 0x7fffffff) << 32 | words[1];
  *nan = magnitude > 0x7ff0000000000000ull;
  return words[0] >> 31 ? -(long long)magnitude - 1 : (long long)magnitude;
}

static int add(long long *low, long long *high, int n, int sign, long long from, long long to)
{
  if ( from > to )
    return n;
  if ( sign )
    low[n] = -to - 1, high[n] = -from - 1;
  else
    low[n] = from, high[n] = to;
  return n + 1;
}

int inv_ccm_compare_fp(const unsigned int *b, int value, long long *low, long long *high)
{
  long long top = 0x7ff0000000000000ll, magnitude;
  int nan, sign = b[0] >> 31, n = 0, direction = sign ? -1 : 1, opposite = sign ? 1 : -1;
  long long key = inv_ccm_compare_fp_order_key(b, &nan);
  if ( nan )
    return value == 2 ? -1 : 0;
  if ( value == 2 )
    return -2;
  magnitude = sign ? -key - 1 : key;
  /* the same sign: the magnitudes' order times the direction */
  if ( value == 0 )
    n = add(low, high, n, sign, magnitude, magnitude);
  else if ( value == direction )
    n = add(low, high, n, sign, magnitude + 1, top);
  else if ( value == -direction )
    n = add(low, high, n, sign, 0, magnitude - 1);
  /* the other sign: zeros and infinities equal when b's mantissa is 0, else b's sign less a's */
  if ( magnitude == 0 || magnitude == top )
  {
    if ( value == 0 )
      n = add(low, high, n, !sign, 0, 0), n = add(low, high, n, !sign, top, top);
    else if ( value == opposite )
      n = add(low, high, n, !sign, 1, top - 1);
  }
  else if ( value == opposite )
    n = add(low, high, n, !sign, 0, top);
  return n;
}
