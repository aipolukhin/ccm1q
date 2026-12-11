/* 00494104 add_type_base_word (READ: the base kind added to an object type header (an aggregate's reference word; 0 past 64 words)) */
#include "ccm1q_raw.h"
int __cdecl add_type_base_word(int header, int words, __int16 bits, int base_word) __asm__("FUN_00494104");

int __cdecl add_type_base_word(int header, int words, __int16 bits, int base_word)
{
  int low_words; // [esp+Ch] [ebp-10h]
  int high_words; // [esp+10h] [ebp-Ch]
  int high_mode; // [esp+14h] [ebp-8h]
  int low_mode; // [esp+18h] [ebp-4h]

  *(_WORD *)(header + 10) |= bits;
  if ( (bits & 0xFu) >= 9 && (bits & 0xFu) <= 0xC || (*(_WORD *)(header + 10) & 0x4000) != 0 )
  {
    if ( *(unsigned __int8 *)(header + 2) >= 0x40u )
      return 0;
    if ( base_word || (*(_WORD *)(header + 10) & 0x4000) != 0 )
      *(_DWORD *)(words + 4 * (unsigned __int8)(*(_BYTE *)(header + 2))++) = base_word;
  }
  else
  {
    low_mode = HIBYTE(*(unsigned __int16 *)(header + 10)) & 7;
    high_mode = (*(unsigned __int16 *)(header + 10) >> 11) & 7;
    if ( high_mode == 2 || high_mode == 3 )
    {
      high_words = 1;
    }
    else if ( high_mode == 1 )
    {
      high_words = 2;
    }
    else
    {
      high_words = 0;
    }
    if ( high_words )
    {
      if ( !*(_DWORD *)(words + 4 * *(unsigned __int8 *)(header + 2) - 4) )
      {
        --*(_BYTE *)(header + 2);
        high_mode = 0;
      }
    }
    else
    {
      high_mode = 0;
    }
    if ( !high_mode )
    {
      if ( low_mode == 2 || low_mode == 3 )
      {
        low_words = 1;
      }
      else if ( low_mode == 1 )
      {
        low_words = 2;
      }
      else
      {
        low_words = 0;
      }
      if ( low_words && !*(_DWORD *)(words + 4 * *(unsigned __int8 *)(header + 2) - 4) )
        --*(_BYTE *)(header + 2);
    }
  }
  return 1;
}
