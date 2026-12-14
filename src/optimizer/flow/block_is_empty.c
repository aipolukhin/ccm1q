#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

int block_is_empty(const SdsSourceFlowBlock *block)
{
  return (block->flags & SDS_BLOCK_HAS_CODE) == 0;
}
