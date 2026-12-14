#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

int is_empty_fall_block(const SdsSourceFlowBlock *block)
{
  return block_is_empty(block) && (block->branch_kind == SDS_BRANCH_FALL_THROUGH || block->branch_kind == SDS_BRANCH_NONE);
}
