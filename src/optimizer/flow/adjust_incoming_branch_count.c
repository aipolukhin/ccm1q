#include "compiler_abi.h"
#include "flow_blocks.h"

void adjust_incoming_branch_count(SdsSourceFlowBlock *block, int delta)
{
  block->incoming_branches += delta;
}
