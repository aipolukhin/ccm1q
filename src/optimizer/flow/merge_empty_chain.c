#include "compiler_abi.h"
#include "branch_folding.h"
#include "flow_labels.h"
#include "ir_action_codes.h"

int poll_break(void);
extern int poll_break_counter;
int is_empty_jump_block(int block);
int is_empty_fall_block(int block);
int add_predecessors(int block, int change);
void set_jump_target(int block, int target);

SdsSourceFlowBlock *merge_empty_chain(SdsSourceFlowBlock *start)
{
  SdsSourceFlowBlock *end = start;
  int followed;
  do
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    followed = 0;
    if ( is_empty_fall_block((int)end) && end->next )
    {
      end->flags |= SDS_BLOCK_CHAIN_VISITED;
      end = end->next;
      followed = 1;
    }
    else if ( is_empty_jump_block((int)end) )
    {
      end->flags |= SDS_BLOCK_CHAIN_VISITED;
      end = end->branch_target;
      followed = 1;
    }
  }
  while ( followed && !(end->flags & SDS_BLOCK_CHAIN_VISITED) );

  SdsSourceFlowBlock *block = start;
  add_predecessors((int)start, -1);
  move_labels(end, start, 0, 0);
  do
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    block->flags &= ~SDS_BLOCK_CHAIN_VISITED;
    if ( is_empty_fall_block((int)block) && block->next )
    {
      block = block->next;
      move_labels(end, block, 0, 0);
    }
    else if ( is_empty_jump_block((int)block) )
    {
      SdsSourceFlowBlock *old_target = block->branch_target;
      add_predecessors((int)old_target, -1);
      set_jump_target((int)block, (int)end);
      block = old_target;
      move_labels(end, block, 0, 0);
    }
  }
  while ( block->flags & SDS_BLOCK_CHAIN_VISITED );
  return end;
}
