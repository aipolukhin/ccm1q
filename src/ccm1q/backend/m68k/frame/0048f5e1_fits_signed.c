/* 0048f5e1 fits_signed (READ: value fits a signed field of the given bit width (32 always)) */
#include "ccm1q_raw.h"
extern int sign_bit_masks[34] __asm__("DAT_004b54c8");
BOOL __cdecl fits_signed(int number, int width) __asm__("FUN_0048f5e1");

BOOL __cdecl fits_signed(int number, int width)
{
  if ( !number || width == 32 )
    return 1;
  return -sign_bit_masks[width] <= number && sign_bit_masks[width] - 1 >= number;
}
