/* 0048f644 constant_fits_width (READ: chkcon asks it at 8/16/32: fits_signed one bit wider, every value from width 31) */
#include "ccm1q_raw.h"
extern BOOL __cdecl fits_signed(int a1, int a2) __asm__("FUN_0048f5e1");
BOOL __cdecl constant_fits_width(int number, int width) __asm__("FUN_0048f644");

BOOL __cdecl constant_fits_width(int number, int width)
{
  return width >= 31 || fits_signed(number, width + 1);
}
