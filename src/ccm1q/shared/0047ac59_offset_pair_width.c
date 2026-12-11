/* 0047ac59 offset_pair_width (READ: 8, 16 or 32: the narrowest width both values less the base (shifted down) fit) */
#include "ccm1q_raw.h"
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
int __cdecl offset_pair_width(int first_value, int second_value, int base_value, int shift_count) __asm__("FUN_0047ac59");

int __cdecl offset_pair_width(int first_value, int second_value, int base_value, int shift_count)
{
  unsigned int first_offset; // [esp+14h] [ebp+8h]
  unsigned int second_offset; // [esp+18h] [ebp+Ch]

  first_offset = first_value - base_value;
  second_offset = second_value - base_value;
  if ( shift_count )
  {
    first_offset >>= shift_count;
    second_offset >>= shift_count;
  }
  if ( fits_unsigned(first_offset, 8) && fits_unsigned(second_offset, 8) )
    return 8;
  if ( fits_unsigned(first_offset, 16) && fits_unsigned(second_offset, 16) )
    return 16;
  return 32;
}
