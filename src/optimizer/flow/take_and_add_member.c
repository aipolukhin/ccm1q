#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

void take_and_add_member(SdsLoopRecord *loop, SdsSourceFlowBlock *block,
                         unsigned char flags, const SdsLoopRecord *removed_loop)
{
  if (block->innermost_loop == removed_loop)
    block->innermost_loop = removed_loop->parent;
  if (!(block->flags & SDS_BLOCK_MARKED_LOOP_MEMBER))
    add_member_marked(loop, block, flags);
}
