/* Inverse of add64 (00494aa1), from its code: (high, low) += (addend high, addend low)
   modulo 2^64, the carry out its value.  So the words before are the sum less the addend
   (one pair); 0 when the value is not the carry of that sum. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add64(unsigned int high_after, unsigned int low_after, unsigned int addend_high, unsigned int addend_low, int value, unsigned int *high,
              unsigned int *low)
{
  unsigned int borrow = addend_low > low_after;
  *low = low_after - addend_low;
  *high = high_after - addend_high - borrow;
  return (borrow ? addend_high >= high_after : addend_high > high_after) == (value != 0);
}
