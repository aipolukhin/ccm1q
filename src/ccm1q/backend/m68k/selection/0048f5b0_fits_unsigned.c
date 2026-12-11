/* 0048f5b0 fits_unsigned (READ: the value has no bits above the width (mask DAT_004b5550)) */
#include "ccm1q_raw.h"
extern int low_bit_masks[34] __asm__("DAT_004b5550");
BOOL __cdecl fits_unsigned(int number, int width) __asm__("FUN_0048f5b0");

BOOL __cdecl fits_unsigned(int number, int width)
{
  return (~low_bit_masks[width] & number) == 0;
}
