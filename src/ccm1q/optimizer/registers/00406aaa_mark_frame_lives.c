/* 00406aaa mark_frame_lives (READ: a variable's life chunks: the lowest frame offset at each live event (flag 1), add_location_life at the offset at a start (2) and dead at an end (4)) */
#include "ccm1q_raw.h"
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
extern int __cdecl add_location_life(int, int, int, int) __asm__("FUN_004518f0");
int __cdecl mark_frame_lives(int variable, int frame_offset) __asm__("FUN_00406aaa");

int __cdecl mark_frame_lives(int variable, int frame_offset)
{
  int result; // eax
  char chunk_flags; // [esp+Ch] [ebp-18h]
  unsigned __int16 j; // [esp+10h] [ebp-14h]
  int base_event; // [esp+14h] [ebp-10h]
  int chunk; // [esp+20h] [ebp-4h]

  base_event = 0;
  result = ccm1q_index_chunks;
  for ( chunk = ccm1q_index_chunks; chunk; chunk = *(_DWORD *)chunk )
  {
    for ( j = 0; *(unsigned __int16 *)(chunk + 4) > (int)j; ++j )
    {
      chunk_flags = *(_BYTE *)(j + chunk + 6);
      if ( (chunk_flags & 1) != 0 && (signed __int32)*(_DWORD *)(chunk + 8 * j + 120) > (signed __int32)frame_offset )
        *(_DWORD *)(chunk + 8 * j + 120) = frame_offset;
      if ( variable )
      {
        if ( (chunk_flags & 2) != 0 )
          add_location_life(variable, 2, frame_offset, base_event + j);
        if ( (chunk_flags & 4) != 0 )
          add_location_life(variable, 0, 0, base_event + j + 1);
      }
    }
    base_event += *(unsigned __int16 *)(chunk + 4);
    result = *(_DWORD *)chunk;
  }
  return result;
}
