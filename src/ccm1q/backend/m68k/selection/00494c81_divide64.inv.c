/* Inverse of divide64 (00494c81), from its code: 64 steps of restoring division of the
   128-bit (remainder:quotient) by the divisor D: both shifted left one (the quotient's top
   bit into the remainder; the remainder's carry kept), and with a carry or a remainder of
   D or more D subtracted (mod 2^64) and a quotient bit 1.  Over the steps the words
   satisfy R ≡ Q0 - q D (mod 2^64): the quotient before is Q0 = (R + q D) mod 2^64 always.
   A remainder before below D keeps every remainder below D: then (R0:Q0) = q D + R (the
   one with R < D: 1).  A remainder before of D or more keeps subtracting until a wrap
   (mod 2^64) and leaves R of D or more or a wrapped run: those R0 are not inverted (-2,
   the quotient before still given). */
#include "ccm1q_raw.h"
#include "inverse.h"

/* q * d + r as a 128-bit (high, low) */
static void multiply_add(unsigned long long q, unsigned long long d, unsigned long long r, unsigned long long *high, unsigned long long *low)
{
  unsigned long long q0 = (unsigned int)q, q1 = q >> 32, d0 = (unsigned int)d, d1 = d >> 32, p00 = q0 * d0, p01 = q0 * d1, p10 = q1 * d0, p11 = q1 * d1, middle, l;
  middle = (p00 >> 32) + (unsigned int)p01 + (unsigned int)p10;
  l = (middle << 32) | (unsigned int)p00;
  *high = p11 + (p01 >> 32) + (p10 >> 32) + (middle >> 32);
  *low = l + r, *high += *low < l;
}

int inv_divide64(const unsigned int *remainder_after, const unsigned int *quotient_after, const unsigned int *divisor, unsigned int *remainder_before,
                 unsigned int *quotient_before)
{
  unsigned long long r = (unsigned long long)remainder_after[0] << 32 | remainder_after[1], q = (unsigned long long)quotient_after[0] << 32 | quotient_after[1],
                     d = (unsigned long long)divisor[0] << 32 | divisor[1], high, low;
  multiply_add(q, d, r, &high, &low);
  quotient_before[0] = (unsigned int)(low >> 32), quotient_before[1] = (unsigned int)low;
  if ( r >= d )
    return -2;
  remainder_before[0] = (unsigned int)(high >> 32), remainder_before[1] = (unsigned int)high;
  return 1;
}
