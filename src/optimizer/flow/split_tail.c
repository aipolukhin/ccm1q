#include "compiler_abi.h"
#include "flow_split.h"

int new_block(void);
void replace_in_successor_preds(int *, int *);
void add_predecessor(int successor, int predecessor);
int bbc_hascode(int block);

SdsSourceFlowBlock *split_tail(SdsSourceFlowBlock *block, SdsAction *merge_action)
{
  SdsSourceFlowBlock *branch_block = (SdsSourceFlowBlock *)new_block();
  branch_block->block_number = 0;
  branch_block->flags |= SDS_BLOCK_REACHABLE | SDS_BLOCK_ENDED | SDS_BLOCK_NO_FALL_THROUGH_ENTRY;

  move_block_tail(block, branch_block, merge_action, branch_block->last_action);
  branch_block->next = block->next;
  block->next = branch_block;

  replace_in_successor_preds((int *)block, (int *)branch_block);
  add_predecessor((int)branch_block, (int)block);
  bbc_hascode((int)branch_block);
  bbc_hascode((int)block);
  return branch_block;
}
