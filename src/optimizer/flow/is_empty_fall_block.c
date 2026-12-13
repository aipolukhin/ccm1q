#include "compiler_abi.h"
#include "ir_action_codes.h"

int is_empty_fall_block(int block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  return (block->flags & SDS_BLOCK_HAS_CODE) == 0 && (block->branch_kind == SDS_BRANCH_FALL_THROUGH || block->branch_kind == SDS_BRANCH_NONE);
}
