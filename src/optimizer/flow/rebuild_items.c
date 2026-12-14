#include "compiler_abi.h"
#include "flow_blocks.h"

void rebuild_items(SdsSourceFlowBlock *first)
{
  SdsSourceFlowBlock *block;

  for (block = first; block; block = block->next)
    rebuild_block_items(block);
}
