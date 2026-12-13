#include "compiler_abi.h"
extern int new_pred_chunk(void);
void __cdecl add_predecessor(int successor_block, int predecessor_block);

void __cdecl add_predecessor(int successor_block, int predecessor_block)
{
  int new_chunk;
  int entry_index;
  int insertion_chunk;
  int chunk;

  if ( successor_block )
  {
    if ( !*(unsigned int *)(successor_block + 96) )
      *(unsigned int *)(successor_block + 96) = new_pred_chunk();
    insertion_chunk = 0;
    for ( chunk = *(unsigned int *)(successor_block + 96); chunk; chunk = *(unsigned int *)chunk )
    {
      insertion_chunk = chunk;
      for ( entry_index = 0; *(unsigned short *)(chunk + 4) > entry_index; ++entry_index )
      {
        if ( predecessor_block == *(unsigned int *)(chunk + 4 * entry_index + 8) )
          return;
      }
    }
    if ( *(unsigned short *)(insertion_chunk + 4) >= 5u )
    {
      new_chunk = new_pred_chunk();
      *(unsigned int *)insertion_chunk = new_chunk;
      insertion_chunk = new_chunk;
    }
    *(unsigned int *)(insertion_chunk + 4 * (unsigned short)(*(unsigned short *)(insertion_chunk + 4))++ + 8) = predecessor_block;
  }
}
