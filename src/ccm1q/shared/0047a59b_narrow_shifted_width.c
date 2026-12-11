/* 0047a59b narrow_shifted_width (READ: a value shifted down: width 8 when DAT_004ae824 allows, the width is above 8 and it fits 8 bits; else 16 when DAT_004ae828 allows and above 16 and it fits; else the width) */
#include "ccm1q_raw.h"
extern char narrow_8_allowed __asm__("DAT_004ae824");
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
extern char ccm1q_ref_004ae828 __asm__("DAT_004ae828");
int __cdecl narrow_shifted_width(unsigned int number, int width, int shift_count) __asm__("FUN_0047a59b");

int __cdecl narrow_shifted_width(unsigned int number, int width, int shift_count)
{
  BOOL fits_16; // [esp+Ch] [ebp-8h]
  BOOL fits_8; // [esp+10h] [ebp-4h]

  if ( shift_count )
    number >>= shift_count;
  fits_8 = narrow_8_allowed && width > 8 && fits_unsigned(number, 8);
  fits_16 = !fits_8 && ccm1q_ref_004ae828 && width > 16 && fits_unsigned(number, 16);
  if ( fits_8 )
    return 8;
  if ( fits_16 )
    return 16;
  return width;
}
