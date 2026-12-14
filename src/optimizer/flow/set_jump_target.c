#include "compiler_abi.h"
#include "flow_blocks.h"

void set_jump_target(int jump_block, int target_block)
{
  if ( jump_block )
  {
    ((SdsSourceFlowBlock *)jump_block)->branch_target = (SdsSourceFlowBlock *)target_block;
    adjust_incoming_branch_count((SdsSourceFlowBlock *)target_block, 1);
  }
}
