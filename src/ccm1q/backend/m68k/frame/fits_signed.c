#include "compiler_abi.h"
extern int sign_bit_masks[34];
int __cdecl fits_signed(int number, int width);

int __cdecl fits_signed(int number, int width)
{
  if ( !number || width == 32 )
    return 1;
  return -sign_bit_masks[width] <= number && sign_bit_masks[width] - 1 >= number;
}
