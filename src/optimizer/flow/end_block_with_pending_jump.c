/* End a block with a jump whose destination will be assigned later. */
#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

SdsSourceFlowBlock *end_block_with_pending_jump(SdsSourceFlowBlock *source)
{
  source->branch_kind = SDS_BRANCH_JUMP;
  source->flags |= SDS_BLOCK_ENDED;
  source->deferred_branch_labels = 0;
  return source;
}
