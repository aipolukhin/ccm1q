#include "compiler_abi.h"
#include "statement_allocation.h"

int add_location_life(int, int, int, int);
int mark_frame_lives(int variable, int frame_offset)
{
  char chunk_flags;
  unsigned short j;
  int base_event;
  SdsStatementAllocationChunk *chunk;

  base_event = 0;
  for ( chunk = statement_allocation_chunks; chunk; chunk = chunk->next )
  {
    for ( j = 0; chunk->count > (int)j; ++j )
    {
      chunk_flags = chunk->lifetime_marks[j];
      if ( (chunk_flags & STATEMENT_IN_LIVE_RANGE) != 0 && chunk->entries[j].frame_offset > frame_offset )
        chunk->entries[j].frame_offset = frame_offset;
      if ( variable )
      {
        if ( (chunk_flags & STATEMENT_STARTS_LIVE_RANGE) != 0 )
          add_location_life(variable, 2, frame_offset, base_event + j);
        if ( (chunk_flags & STATEMENT_ENDS_LIVE_RANGE) != 0 )
          add_location_life(variable, 0, 0, base_event + j + 1);
      }
    }
    base_event += chunk->count;
  }
  return 0;
}
