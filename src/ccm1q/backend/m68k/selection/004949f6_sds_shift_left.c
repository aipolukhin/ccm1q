/* 004949f6 sds_shift_left (READ: 64-bit shift left of (high, low) by a count, a word ORed into the low; the old high sign bit its value) */
#include "ccm1q_raw.h"
BOOL __cdecl sds_shift_left(int high_word, int *low_part, int shift_count, int fill) __asm__("FUN_004949f6");

BOOL __cdecl sds_shift_left(int high_word, int *low_part, int shift_count, int fill)
{
  BOOL sign_bit; // [esp+Ch] [ebp-4h]

  sign_bit = *(char *)(high_word + 3) < 0;
  if ( shift_count >= 32 )
  {
    *(_DWORD *)high_word = *low_part;
    *low_part = 0;
    shift_count -= 32;
  }
  if ( shift_count < 32 )
  {
    if ( shift_count > 0 )
    {
      *(_DWORD *)high_word = ((unsigned int)*low_part >> (32 - shift_count)) | (*(_DWORD *)high_word << shift_count);
      *low_part = fill | (*low_part << shift_count);
    }
  }
  else
  {
    *(_DWORD *)high_word = 0;
  }
  return sign_bit;
}
