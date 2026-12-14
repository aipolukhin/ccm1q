/* Mark the block as a jump record and clear its target or pending label list. */
#include "compiler_abi.h"
#include "ir_action_codes.h"

int ccm1q_record_existing(int block)
{
  SdsSourceFlowBlock *source = (SdsSourceFlowBlock *)block;
  source->branch_kind = SDS_BRANCH_JUMP;
  source->flags |= SDS_BLOCK_ENDED;
  source->deferred_branch_labels = 0;
  return block;
}
