#include "compiler_abi.h"
extern int ccm1q_index_chunks;
extern int __cdecl add_location_life(int, int, int, int);
int __cdecl mark_frame_lives(int variable, int frame_offset);

int __cdecl mark_frame_lives(int variable, int frame_offset)
{
  int result;
  char chunk_flags;
  unsigned short j;
  int base_event;
  int chunk;

  base_event = 0;
  result = ccm1q_index_chunks;
  for ( chunk = ccm1q_index_chunks; chunk; chunk = *(unsigned int *)chunk )
  {
    for ( j = 0; *(unsigned short *)(chunk + 4) > (int)j; ++j )
    {
      chunk_flags = *(unsigned char *)(j + chunk + 6);
      if ( (chunk_flags & 1) != 0 && (signed int)*(unsigned int *)(chunk + 8 * j + 120) > (signed int)frame_offset )
        *(unsigned int *)(chunk + 8 * j + 120) = frame_offset;
      if ( variable )
      {
        if ( (chunk_flags & 2) != 0 )
          add_location_life(variable, 2, frame_offset, base_event + j);
        if ( (chunk_flags & 4) != 0 )
          add_location_life(variable, 0, 0, base_event + j + 1);
      }
    }
    base_event += *(unsigned short *)(chunk + 4);
    result = *(unsigned int *)chunk;
  }
  return result;
}
