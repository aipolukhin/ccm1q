#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

void add_member_listed(SdsLoopRecord *loop, SdsSourceFlowBlock *block, unsigned char member_flags)
{
  if (!(block->flags & SDS_BLOCK_MARKED_LOOP_MEMBER)) {
    add_member_marked(loop, block, member_flags);
    block->worklist_next = loop_member_worklist;
    loop_member_worklist = block;
  }
}
