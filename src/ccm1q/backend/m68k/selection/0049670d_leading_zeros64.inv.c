/* Inverse of leading_zeros64 (0049670d), from its code: the high word's leading zeros
   when it is not 0, else the low word's plus 32, 0 for both 0.  So a count gives the high
   words of inv_leading_zero_count (count < 32; 0 also with both 0), or high 0 and the low
   words of count - 32. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_leading_zeros64(int zeros, unsigned int *high_low, unsigned int *high_high, unsigned int *low_low, unsigned int *low_high, int *both_zero)
{
  int with_zero;
  *both_zero = zeros == 0;
  if ( zeros >= 0 && zeros < 32 )
  {
    if ( !inv_leading_zero_count(zeros, high_low, high_high, &with_zero) )
      return 0;
    *low_low = 0, *low_high = 0xffffffffu;
    return 1;
  }
  if ( zeros >= 32 && zeros < 64 )
  {
    *high_low = *high_high = 0;
    return inv_leading_zero_count(zeros - 32, low_low, low_high, &with_zero);
  }
  return 0;
}
