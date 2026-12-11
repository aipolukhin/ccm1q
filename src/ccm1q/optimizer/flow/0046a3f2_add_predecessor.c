/* 0046a3f2 add_predecessor (READ: find_block_predecessors records a block as its successor's predecessor) */
#include "ccm1q_raw.h"
extern int new_pred_chunk(void) __asm__("FUN_0046a4f1");
void __cdecl add_predecessor(int successor_block, int predecessor_block) __asm__("FUN_0046a3f2");

void __cdecl add_predecessor(int successor_block, int predecessor_block)
{
  int new_chunk; // [esp+Ch] [ebp-18h]
  int entry_index; // [esp+14h] [ebp-10h]
  int insertion_chunk; // [esp+18h] [ebp-Ch]
  int chunk; // [esp+1Ch] [ebp-8h]

  if ( successor_block )
  {
    if ( !*(_DWORD *)(successor_block + 96) )
      *(_DWORD *)(successor_block + 96) = new_pred_chunk();
    insertion_chunk = 0;
    for ( chunk = *(_DWORD *)(successor_block + 96); chunk; chunk = *(_DWORD *)chunk )
    {
      insertion_chunk = chunk;
      for ( entry_index = 0; *(unsigned __int16 *)(chunk + 4) > entry_index; ++entry_index )
      {
        if ( predecessor_block == *(_DWORD *)(chunk + 4 * entry_index + 8) )
          return;
      }
    }
    if ( *(unsigned __int16 *)(insertion_chunk + 4) >= 5u )
    {
      new_chunk = new_pred_chunk();
      *(_DWORD *)insertion_chunk = new_chunk;
      insertion_chunk = new_chunk;
    }
    *(_DWORD *)(insertion_chunk + 4 * (unsigned __int16)(*(_WORD *)(insertion_chunk + 4))++ + 8) = predecessor_block;
  }
}
