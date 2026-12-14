/* Test branch edges and maintain their incoming counts. */
#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

int block_ends_in_jump(const SdsSourceFlowBlock *block)
{
  return block->branch_kind == SDS_BRANCH_JUMP || block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION;
}

int block_is_empty(const SdsSourceFlowBlock *block)
{
  return (block->flags & SDS_BLOCK_HAS_CODE) == 0;
}

int is_empty_jump_block(const SdsSourceFlowBlock *block)
{
  return block_is_empty(block) && block_ends_in_jump(block);
}

int is_empty_void_return_block(int block)
{
  const SdsSourceFlowBlock *source = (const SdsSourceFlowBlock *)block;
  return !(source->flags & SDS_BLOCK_HAS_CODE) &&
         source->branch_kind == SDS_BRANCH_RETURN_VALUE && !source->branch_expression;
}

int is_empty_fall_block(const SdsSourceFlowBlock *block)
{
  return block_is_empty(block) && (block->branch_kind == SDS_BRANCH_FALL_THROUGH || block->branch_kind == SDS_BRANCH_NONE);
}

int falls_into(const SdsSourceFlowBlock *block, const SdsSourceFlowBlock *next_block)
{
  return block->next == next_block;
}

void adjust_incoming_branch_count(SdsSourceFlowBlock *block, int delta)
{
  block->incoming_branches += delta;
}
