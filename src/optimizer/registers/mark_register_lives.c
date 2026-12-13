#include "compiler_abi.h"
#include "statement_allocation.h"

extern unsigned int register_masks[24];
int add_location_life(int, int, int, int);
int mark_register_lives(int variable, int register_index)
{
  char chunk_flags;
  unsigned short j;
  unsigned int live_mask;
  int base_event;
  SdsStatementAllocationChunk *chunk;

  live_mask = register_masks[register_index];
  base_event = 0;
  for ( chunk = statement_allocation_chunks; chunk; chunk = chunk->next )
  {
    for ( j = 0; chunk->count > (int)j; ++j )
    {
      chunk_flags = chunk->lifetime_marks[j];
      if ( (chunk_flags & STATEMENT_IN_LIVE_RANGE) != 0 )
        chunk->entries[j].registers |= live_mask;
      if ( variable )
      {
        if ( (chunk_flags & STATEMENT_STARTS_LIVE_RANGE) != 0 )
          add_location_life(variable, 1, register_index, base_event + j);
        if ( (chunk_flags & STATEMENT_ENDS_LIVE_RANGE) != 0 )
          add_location_life(variable, 0, 0, base_event + j + 1);
      }
    }
    base_event += chunk->count;
  }
  return 0;
}
