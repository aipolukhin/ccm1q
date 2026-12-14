#include "compiler_abi.h"

unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
void mark_tree_bit(int parent_block, unsigned int bit_index)
{
  SdsSourceFlowBlock *parent = (SdsSourceFlowBlock *)parent_block;

  if ( parent )
  {
    ++parent->dominator_depth;
    bv_set(parent->dominators, bit_index, 1);
    for ( SdsSourceFlowBlock *child = parent->first_dominator_child; child; child = child->next_dominator_sibling )
      mark_tree_bit((int)child, bit_index);
  }
}
