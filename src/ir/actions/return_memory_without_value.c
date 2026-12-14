#include "compiler_abi.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

void return_memory_without_value(SdsSourceFlowBlock *block)
{
  block->branch_kind = SDS_BRANCH_RETURN_MEMORY;
  block->flags |= SDS_BLOCK_ENDED;
}
