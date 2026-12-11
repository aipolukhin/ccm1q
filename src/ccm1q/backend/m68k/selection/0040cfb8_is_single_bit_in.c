/* 0040cfb8 is_single_bit_in (READ: one of sign_bit_masks[low+1..high] (1 << low .. 1 << (high - 1)); chkcon, make_binary_folded) */
#include "ccm1q_raw.h"
extern int sign_bit_masks[34] __asm__("DAT_004b54c8");
int __cdecl is_single_bit_in(int candidate, int low_width, int high_width) __asm__("FUN_0040cfb8");

int __cdecl is_single_bit_in(int candidate, int low_width, int high_width)
{
  int width; // [esp+Ch] [ebp-4h]

  for ( width = low_width + 1; width <= high_width; ++width )
  {
    if ( sign_bit_masks[width] == candidate )
      return 1;
  }
  return 0;
}
