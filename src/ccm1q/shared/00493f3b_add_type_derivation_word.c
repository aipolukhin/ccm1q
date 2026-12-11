/* 00493f3b add_type_derivation_word (READ: a derivation (pointer, array, function, member) added to an object type header's words) */
#include "ccm1q_raw.h"
extern int member_pointer_index __asm__("DAT_004be88c");
int __cdecl add_type_derivation_word(int header, int words, int kind, int derivation_word) __asm__("FUN_00493f3b");

int __cdecl add_type_derivation_word(int header, int words, int kind, int derivation_word)
{
  int words_taken; // [esp+10h] [ebp-Ch]
  int low_mode; // [esp+18h] [ebp-4h]

  if ( kind == 2 || kind == 3 )
  {
    words_taken = 1;
  }
  else if ( kind == 1 )
  {
    words_taken = 2;
  }
  else
  {
    words_taken = 0;
  }
  low_mode = HIBYTE(*(unsigned __int16 *)(header + 10)) & 7;
  if ( low_mode && ((*(unsigned __int16 *)(header + 10) >> 11) & 7) != 0 )
  {
    if ( !words_taken )
      words_taken = 1;
    if ( words_taken + *(unsigned __int8 *)(header + 2) >= 64 )
      return 0;
    *(_WORD *)(header + 10) |= 0x4000u;
    *(_DWORD *)(words + 4 * (unsigned __int8)(*(_BYTE *)(header + 2))++) = derivation_word | (kind << 28);
    if ( words_taken > 1 )
      *(_DWORD *)(words + 4 * (unsigned __int8)(*(_BYTE *)(header + 2))++) = member_pointer_index | (kind << 28);
    *(_DWORD *)(words + 4 * *(unsigned __int8 *)(header + 2)) = 0;
  }
  else
  {
    *(_WORD *)(header + 10) |= (_WORD)kind << (3 * (low_mode != 0) + 8);
    if ( words_taken )
    {
      *(_DWORD *)(words + 4 * (unsigned __int8)(*(_BYTE *)(header + 2))++) = derivation_word;
      if ( words_taken > 1 )
        *(_DWORD *)(words + 4 * (unsigned __int8)(*(_BYTE *)(header + 2))++) = member_pointer_index;
      *(_DWORD *)(words + 4 * *(unsigned __int8 *)(header + 2)) = 0;
    }
  }
  return 1;
}
