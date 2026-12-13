#include "compiler_abi.h"
extern int power_inexact;
extern int power_out_of_range;
extern int sign_bit_masks_below[];
extern int power_value;
extern int sign_bit_masks[34];
extern int power_exponent;
int *__cdecl power_of_two(int number);

int *__cdecl power_of_two(int number)
{
  int width;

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
