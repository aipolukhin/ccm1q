/* 00406440 init_index_chunks (READ: the index chunks DAT_004bd668 made anew for the count: 1016-byte chunks (allocate_block1016) of up to 112 entries {minimum, flags} and their byte flags 0) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl allocate_block1016(int) __asm__("FUN_00429db5");
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
int __cdecl init_index_chunks(unsigned int entry_count, int flags_word, int minimum_word) __asm__("FUN_00406440");

int __cdecl init_index_chunks(unsigned int entry_count, int flags_word, int minimum_word)
{
  int result; // eax
  _DWORD *entry_words; // edx
  unsigned __int16 entry_at; // [esp+Ch] [ebp-18h]
  int chunk; // [esp+20h] [ebp-4h]

  allocate_block1016(&ccm1q_index_chunks);
  result = ccm1q_index_chunks;
  chunk = ccm1q_index_chunks;
  while ( entry_count )
  {
    if ( entry_count > 0x70 )
      *(_WORD *)(chunk + 4) = 112;
    else
      *(_WORD *)(chunk + 4) = entry_count;
    for ( entry_at = 0; *(unsigned __int16 *)(chunk + 4) > (int)entry_at; ++entry_at )
    {
      entry_words = (_DWORD *)(chunk + 8 * entry_at + 120);
      *entry_words = minimum_word;
      entry_words[1] = flags_word;
      *(_BYTE *)(entry_at + chunk + 6) = 0;
    }
    entry_count -= *(unsigned __int16 *)(chunk + 4);
    if ( entry_count )
    {
      allocate_block1016(chunk);
      result = *(_DWORD *)chunk;
      chunk = *(_DWORD *)chunk;
    }
    else
    {
      result = chunk;
      *(_DWORD *)chunk = 0;
    }
  }
  return result;
}
