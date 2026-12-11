/* 0048ff80 power_of_two (READ: flags out of range / not exact, 2^k, k for a value (construct_75, construct_80, make_assignment)) */
#include "ccm1q_raw.h"
extern int power_inexact __asm__("DAT_004bb91c");
extern int power_out_of_range __asm__("DAT_004bb918");
extern int sign_bit_masks_below[] __asm__("DAT_004b54c4");
extern int power_value __asm__("DAT_004bb920");
extern int sign_bit_masks[34] __asm__("DAT_004b54c8");
extern int power_exponent __asm__("DAT_004bb924");
int *__cdecl power_of_two(int number) __asm__("FUN_0048ff80");

int *__cdecl power_of_two(int number)
{
  int width; // [esp+Ch] [ebp-4h]

  if ( number >= 1 && number <= 0x40000000 )
  {
    power_inexact = 0;
    power_out_of_range = 0;
    for ( width = 31; sign_bit_masks_below[width] >= number; --width )
      ;
    power_value = sign_bit_masks[width];
    power_exponent = width - 1;
    if ( power_value != number )
      power_inexact = 1;
  }
  else
  {
    power_out_of_range = 1;
  }
  return &power_out_of_range;
}
