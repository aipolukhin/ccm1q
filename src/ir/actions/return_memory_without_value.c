#include "compiler_abi.h"
#include "ir_action_codes.h"

int return_memory_without_value(int return_block)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)return_block;
  block->branch_kind = SDS_BRANCH_RETURN_MEMORY;
  block->flags |= SDS_BLOCK_ENDED;
  return return_block;
}
