#include "compiler_abi.h"
#include "host_scalar_types.h"

extern int low_bit_masks[34];
int fits_unsigned(int number, int width)
{
  return (~low_bit_masks[width] & number) == 0;
}
