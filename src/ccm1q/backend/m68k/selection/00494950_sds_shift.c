/* 00494950. Right-shift two words and return the original low bit. */
#include "ccm1q_raw.h"
int __cdecl sds_shift(unsigned int *high_part, int *low_part, int shift_count, int fill) __asm__("FUN_00494950");

int __cdecl sds_shift(unsigned int *high_part, int *low_part, int shift_count, int fill)
{
  int low_bit; // [esp+Ch] [ebp-4h]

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
      *low_part = ((unsigned int)*low_part >> shift_count) | (*high_part << (32 - shift_count));
      *high_part = (*high_part >> shift_count) | (fill == 0 ? 0 : 0x80000000);
    }
  }
  else
  {
    *low_part = 0;
  }
  return low_bit;
}
