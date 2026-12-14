#include "compiler_abi.h"
#include "ir_action_codes.h"

int is_empty_void_return_block(int block)
{
  const SdsSourceFlowBlock *source = (const SdsSourceFlowBlock *)block;
  return !(source->flags & SDS_BLOCK_HAS_CODE) &&
         source->branch_kind == SDS_BRANCH_RETURN_VALUE && !source->branch_expression;
}
