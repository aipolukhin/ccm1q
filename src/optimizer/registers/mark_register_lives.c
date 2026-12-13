#include "compiler_abi.h"
extern unsigned int register_masks[24];
extern int ccm1q_index_chunks;
extern int __cdecl add_location_life(int, int, int, int);
int __cdecl mark_register_lives(int variable, int register_index);

int __cdecl mark_register_lives(int variable, int register_index)
{
  int result;
  char chunk_flags;
  unsigned short j;
  unsigned int live_mask;
  int base_event;
  int chunk;

  live_mask = register_masks[register_index];
  base_event = 0;
  result = ccm1q_index_chunks;
  for ( chunk = ccm1q_index_chunks; chunk; chunk = *(unsigned int *)chunk )
  {
    for ( j = 0; *(unsigned short *)(chunk + 4) > (int)j; ++j )
    {
      chunk_flags = *(unsigned char *)(j + chunk + 6);
      if ( (chunk_flags & 1) != 0 )
        *(unsigned int *)(chunk + 8 * j + 124) |= live_mask;
      if ( variable )
      {
        if ( (chunk_flags & 2) != 0 )
          add_location_life(variable, 1, register_index, base_event + j);
        if ( (chunk_flags & 4) != 0 )
          add_location_life(variable, 0, 0, base_event + j + 1);
      }
    }
    base_event += *(unsigned short *)(chunk + 4);
    result = *(unsigned int *)chunk;
  }
  return result;
}
