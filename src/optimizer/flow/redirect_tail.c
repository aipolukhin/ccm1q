#include "compiler_abi.h"
#include "flow_blocks.h"
#include "flow_labels.h"
#include "ir_action_codes.h"

void redirect_tail(SdsSourceFlowBlock *block, SdsAction *merge_action, SdsSourceFlowBlock *target)
{
  SdsSourceFlowBlock *old_target;

  if ( block->branch_kind == SDS_BRANCH_FALL_THROUGH )
  {
    remove_predecessor(block->next, block);
  }
  else
  {
    old_target = block->branch_target;
    adjust_incoming_branch_count(old_target, -1);
    remove_predecessor(old_target, block);
  }
  remove_code(block, merge_action);
  move_labels(target, block, merge_action, 0);
  block->branch_kind = SDS_BRANCH_JUMP;
  set_jump_target(block, target);
  add_predecessor(target, block);
  refresh_block_code_flag(block);
  block->next->flags |= SDS_BLOCK_SYNC_STACK_AFTER_JUMP;
}
