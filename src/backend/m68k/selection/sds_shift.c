/* Shift a pair of words right and return the shifted-out bit. */
#include "compiler_abi.h"
#include "float_arithmetic.h"

int sds_shift(unsigned int *high_part, unsigned int *low_part, int shift_count, int fill)
{
  int low_bit;

  low_bit = *low_part & 1;
  if ( shift_count >= 32 )
  {
    *low_part = *high_part;
    *high_part = 0;
    shift_count -= 32;
  }
  if ( shift_count < 32 )
  {
    if ( shift_count > 0 )
    {
      *low_part = (*low_part >> shift_count) | (*high_part << (32 - shift_count));
      *high_part = (*high_part >> shift_count) | (fill == 0 ? 0 : 0x80000000);
    }
  }
  else
  {
    *low_part = 0;
  }
  return low_bit;
}
