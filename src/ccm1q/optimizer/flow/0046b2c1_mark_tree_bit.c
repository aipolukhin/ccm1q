/* 0046b2c1 mark_tree_bit (READ: a bit set and a count raised over a block tree) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
void __cdecl mark_tree_bit(int parent_block, unsigned int bit_index) __asm__("FUN_0046b2c1");

void __cdecl mark_tree_bit(int parent_block, unsigned int bit_index)
{
  int child_block; // [esp+Ch] [ebp-4h]

  if ( parent_block )
  {
    ++*(_DWORD *)(parent_block + 88);
    bv_set(*(SdsBitmapChunkCandidate **)(parent_block + 92), bit_index, 1);
    for ( child_block = *(_DWORD *)(parent_block + 80); child_block; child_block = *(_DWORD *)(child_block + 84) )
      mark_tree_bit(child_block, bit_index);
  }
}
