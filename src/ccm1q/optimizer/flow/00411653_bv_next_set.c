/* 00411653 bv_next_set (READ: the first set bit at or after a start) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004a1ed0[32] __asm__("DAT_004a1ed0");
int __cdecl bv_next_set(_DWORD *chunk, int start_bit) __asm__("FUN_00411653");

int __cdecl bv_next_set(_DWORD *chunk, int start_bit)
{
  int bit; // [esp+Ch] [ebp-1Ch]
  unsigned int word_index; // [esp+10h] [ebp-18h]
  unsigned int start_word; // [esp+18h] [ebp-10h]
  int words_skipped; // [esp+1Ch] [ebp-Ch]
  int word_bit_base; // [esp+20h] [ebp-8h]

  start_word = start_bit / 32;
  word_bit_base = 0;
  words_skipped = 0;
  while ( chunk )
  {
    if ( words_skipped + chunk[1] <= start_word )
    {
      word_bit_base += 32 * chunk[1];
    }
    else
    {
      for ( word_index = 0; chunk[1] > word_index; ++word_index )
      {
        if ( words_skipped + word_index >= start_word )
        {
          for ( bit = word_bit_base; word_bit_base + 32 > bit; ++bit )
          {
            if ( start_bit <= bit && (chunk[word_index + 2] & ccm1q_ref_004a1ed0[bit & 0x1F]) != 0 )
              return bit;
          }
        }
        word_bit_base += 32;
      }
    }
    words_skipped += chunk[1];
    chunk = (_DWORD *)*chunk;
  }
  return -1;
}
