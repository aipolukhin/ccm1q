/* Inverse of normalize64 (00494b35), from its code: 0 (nothing moved) when the high
   word's top bit is set or both words are 0; else (high, low) shifted left by its leading
   zeros (leading_zeros64, sds_shift_left with no fill), the count its value.  So a count 0
   leaves the words (their top bit set, or both 0); a count n gives the words shifted back
   right by n (their top bit set after: the n bits out were 0).  0 when not one. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_normalize64(unsigned int high_after, unsigned int low_after, int zeros, unsigned int *high, unsigned int *low)
{
  unsigned long long words = (unsigned long long)high_after << 32 | low_after;
  if ( !zeros )
  {
    *high = high_after, *low = low_after;
    return (high_after >> 31) || !words;
  }
  if ( zeros < 0 || zeros > 63 || !(high_after >> 31) || (words << (64 - zeros) >> (64 - zeros)) )
    return 0;   /* (normalized: the top bit set, the low bits shifted in 0) */
  words >>= zeros;
  *high = (unsigned int)(words >> 32), *low = (unsigned int)words;
  return 1;
}
