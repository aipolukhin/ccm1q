#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

int block_ends_in_jump(const SdsSourceFlowBlock *block)
{
  return block->branch_kind == SDS_BRANCH_JUMP || block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION;
}
