/* Inverse of leading_zero_count (004966a0), from its code: 0 for 0, else the zero bits
   above the word's highest set bit.  So a count v gives the words [2^(31 - v), 2^(32 - v)
   - 1] (unsigned), and 0 also the word 0 (*with_zero). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_leading_zero_count(int zeros, unsigned int *low, unsigned int *high, int *with_zero)
{
  if ( zeros < 0 || zeros > 31 )
    return 0;
  *low = 1u << (31 - zeros);
  *high = zeros ? (1u << (32 - zeros)) - 1 : 0xffffffffu;
  *with_zero = zeros == 0;
  return 1;
}
