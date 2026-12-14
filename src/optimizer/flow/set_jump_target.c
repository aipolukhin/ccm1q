#include "compiler_abi.h"
#include "flow_blocks.h"

void set_jump_target(SdsSourceFlowBlock *jump_block, SdsSourceFlowBlock *target_block)
{
  if ( jump_block )
  {
    jump_block->branch_target = target_block;
    adjust_incoming_branch_count(target_block, 1);
  }
}
