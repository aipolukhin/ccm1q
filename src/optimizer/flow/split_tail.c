#include "compiler_abi.h"
#include "flow_blocks.h"
#include "flow_split.h"


SdsSourceFlowBlock *split_tail(SdsSourceFlowBlock *block, SdsAction *merge_action)
{
  SdsSourceFlowBlock *branch_block = new_block();
  branch_block->block_number = 0;
  branch_block->flags |= SDS_BLOCK_REACHABLE | SDS_BLOCK_ENDED | SDS_BLOCK_NO_FALL_THROUGH_ENTRY;

  move_block_tail(block, branch_block, merge_action, branch_block->last_action);
  branch_block->next = block->next;
  block->next = branch_block;

  replace_in_successor_preds(block, branch_block);
  add_predecessor(branch_block, block);
  refresh_block_code_flag(branch_block);
  refresh_block_code_flag(block);
  return branch_block;
}
