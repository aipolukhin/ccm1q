#include "compiler_abi.h"
#include "flow_blocks.h"
#include "flow_labels.h"
#include "ir_action_codes.h"

void sub_pred(int, int);
int add_predecessors(int, int);
int remove_code(int, int);
void set_jump_target(int, int);
int bbc_hascode(int);
int redirect_tail(int block_address, int merge_action, int branch_block)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  int result;
  SdsSourceFlowBlock *old_target;

  if ( block->branch_kind == SDS_BRANCH_FALL_THROUGH )
  {
    sub_pred((int)block->next, block_address);
  }
  else
  {
    old_target = block->branch_target;
    add_predecessors((int)old_target, -1);
    sub_pred((int)old_target, block_address);
  }
  remove_code(block_address, merge_action);
  move_labels((SdsSourceFlowBlock *)branch_block, block, (SdsAction *)merge_action, 0);
  block->branch_kind = SDS_BRANCH_JUMP;
  set_jump_target(block_address, branch_block);
  add_predecessor((SdsSourceFlowBlock *)branch_block, block);
  bbc_hascode(block_address);
  result = (int)block->next;
  block->next->flags |= SDS_BLOCK_SYNC_STACK_AFTER_JUMP;
  return result;
}
