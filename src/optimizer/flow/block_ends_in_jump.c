#include "compiler_abi.h"
#include "ir_action_codes.h"

int block_ends_in_jump(int block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  return block->branch_kind == SDS_BRANCH_JUMP || block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION;
}
