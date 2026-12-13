#include "compiler_abi.h"
extern int low_bit_masks[34];
int __cdecl fits_unsigned(int number, int width);

int __cdecl fits_unsigned(int number, int width)
{
  return (~low_bit_masks[width] & number) == 0;
}
