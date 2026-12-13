#include "compiler_abi.h"
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
void __cdecl mark_tree_bit(int parent_block, unsigned int bit_index);

void __cdecl mark_tree_bit(int parent_block, unsigned int bit_index)
{
  int child_block;

  if ( parent_block )
  {
    ++*(unsigned int *)(parent_block + 88);
    bv_set(*(SdsBitmapChunk **)(parent_block + 92), bit_index, 1);
    for ( child_block = *(unsigned int *)(parent_block + 80); child_block; child_block = *(unsigned int *)(child_block + 84) )
      mark_tree_bit(child_block, bit_index);
  }
}
