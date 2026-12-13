#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

void add_member_marked(SdsLoopRecord *loop, SdsSourceFlowBlock *block, unsigned char flags)
{
  block->flags |= SDS_BLOCK_MARKED_LOOP_MEMBER;
  add_member(loop, block, flags);
}
