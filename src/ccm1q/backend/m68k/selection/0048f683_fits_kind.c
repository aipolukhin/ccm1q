/* 0048f683 fits_kind (READ: fits_unsigned, fits_signed or 0048f644 by the signed argument (0, 1, other)) */
#include "ccm1q_raw.h"
extern BOOL __cdecl fits_unsigned(int a1, int a2) __asm__("FUN_0048f5b0");
extern BOOL __cdecl fits_signed(int a1, int a2) __asm__("FUN_0048f5e1");
extern BOOL __cdecl constant_fits_width(int a1, int a2) __asm__("FUN_0048f644");
BOOL __cdecl fits_kind(int number, int width, int kind) __asm__("FUN_0048f683");

BOOL __cdecl fits_kind(int number, int width, int kind)
{
  if ( !kind )
    return fits_unsigned(number, width);
  if ( kind == 1 )
    return fits_signed(number, width);
  return constant_fits_width(number, width);
}
