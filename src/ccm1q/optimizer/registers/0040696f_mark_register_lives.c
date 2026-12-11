/* 0040696f mark_register_lives (READ: a variable's life chunks (ccm1q_index_chunks): the register's mask at each live event (flag 1), add_location_life in the register at a start (2) and dead at an end (4)) */
#include "ccm1q_raw.h"
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
extern int __cdecl add_location_life(int, int, int, int) __asm__("FUN_004518f0");
int __cdecl mark_register_lives(int variable, int register_index) __asm__("FUN_0040696f");

int __cdecl mark_register_lives(int variable, int register_index)
{
  int result; // eax
  char chunk_flags; // [esp+Ch] [ebp-1Ch]
  unsigned __int16 j; // [esp+10h] [ebp-18h]
  unsigned int live_mask; // [esp+14h] [ebp-14h]
  int base_event; // [esp+18h] [ebp-10h]
  int chunk; // [esp+24h] [ebp-4h]

  live_mask = register_masks[register_index];
  base_event = 0;
  result = ccm1q_index_chunks;
  for ( chunk = ccm1q_index_chunks; chunk; chunk = *(_DWORD *)chunk )
  {
    for ( j = 0; *(unsigned __int16 *)(chunk + 4) > (int)j; ++j )
    {
      chunk_flags = *(_BYTE *)(j + chunk + 6);
      if ( (chunk_flags & 1) != 0 )
        *(_DWORD *)(chunk + 8 * j + 124) |= live_mask;
      if ( variable )
      {
        if ( (chunk_flags & 2) != 0 )
          add_location_life(variable, 1, register_index, base_event + j);
        if ( (chunk_flags & 4) != 0 )
          add_location_life(variable, 0, 0, base_event + j + 1);
      }
    }
    base_event += *(unsigned __int16 *)(chunk + 4);
    result = *(_DWORD *)chunk;
  }
  return result;
}
