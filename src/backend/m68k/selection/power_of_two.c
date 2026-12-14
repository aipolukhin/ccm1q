#include "compiler_abi.h"
#include "host_scalar_types.h"

extern SdsPowerOfTwo power_of_two_result;
extern int sign_bit_masks_below[];
extern int sign_bit_masks[34];

const SdsPowerOfTwo *power_of_two(int number)
{
  int width;

  if (number >= 1 && number <= 0x40000000) {
    power_of_two_result.inexact = 0;
    power_of_two_result.out_of_range = 0;
    for (width = 31; sign_bit_masks_below[width] >= number; --width)
      ;
    power_of_two_result.value = sign_bit_masks[width];
    power_of_two_result.exponent = width - 1;
    if (power_of_two_result.value != number)
      power_of_two_result.inexact = 1;
  } else {
    power_of_two_result.out_of_range = 1;
  }
  return &power_of_two_result;
}
