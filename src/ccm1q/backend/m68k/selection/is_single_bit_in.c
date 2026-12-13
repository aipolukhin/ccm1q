#include "compiler_abi.h"
extern int sign_bit_masks[34];
int __cdecl is_single_bit_in(int candidate, int low_width, int high_width);

int __cdecl is_single_bit_in(int candidate, int low_width, int high_width)
{
  int width;

  for ( width = low_width + 1; width <= high_width; ++width )
  {
    if ( sign_bit_masks[width] == candidate )
      return 1;
  }
  return 0;
}
