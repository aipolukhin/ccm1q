/* Divide the internal two-word significands and write the quotient words. */
#include "compiler_abi.h"
extern int __cdecl sds_shift_left(int, int *, int, int);
void __cdecl divide64(unsigned int *remainder_high, int *remainder_low, int quotient_high, int *quotient_low, unsigned int *divisor_high, unsigned int *divisor_low);

void __cdecl divide64(unsigned int *remainder_high, int *remainder_low, int quotient_high, int *quotient_low, unsigned int *divisor_high, unsigned int *divisor_low)
{
  int quotient_carry;
  int step;

  for ( step = 0; step < 64; ++step )
  {
    quotient_carry = sds_shift_left(quotient_high, quotient_low, 1, 0);
    if ( sds_shift_left((int)remainder_high, remainder_low, 1, quotient_carry) || *divisor_high < *remainder_high || *divisor_high == *remainder_high && *divisor_low <= (unsigned int)*remainder_low )
    {
      if ( *divisor_low > (unsigned int)*remainder_low )
      {
        *remainder_low -= *divisor_low;
        *remainder_high -= *divisor_high + 1;
      }
      else
      {
        *remainder_low -= *divisor_low;
        *remainder_high -= *divisor_high;
      }
      ++*quotient_low;
    }
  }
}
