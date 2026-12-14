#include "compiler_abi.h"
#include "flow_blocks.h"

int falls_into(const SdsSourceFlowBlock *block, const SdsSourceFlowBlock *next_block)
{
  return block->next == next_block;
}
