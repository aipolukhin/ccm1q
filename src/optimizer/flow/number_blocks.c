#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

void number_blocks(SdsSourceFlowBlock *first)
{
  unsigned int ordinal = 0;
  SdsSourceFlowBlock *block;

  for (block = first; block; block = block->next) {
    block->block_number = ordinal++;
    block->flags &= ~(SDS_BLOCK_REACHABLE | SDS_BLOCK_PRESERVED_REACHABILITY_ROOT);
  }

  mark_reachable(first);
  for (block = first; block; block = block->next) {
    if (block->flags & SDS_BLOCK_PRESERVE_ENTRY) {
      block->flags |= SDS_BLOCK_PRESERVED_REACHABILITY_ROOT;
      mark_reachable(block);
    }
  }
}
