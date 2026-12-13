#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

void keep_deepest_block(SdsSourceFlowBlock *block, SdsLoopRecord *candidate)
{
  block->flags &= ~SDS_BLOCK_MARKED_LOOP_MEMBER;
  if (!block->innermost_loop || block->innermost_loop->depth < candidate->depth)
    block->innermost_loop = candidate;
}
