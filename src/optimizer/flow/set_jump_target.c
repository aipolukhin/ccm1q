#include "compiler_abi.h"

int add_predecessors(int, int);
void set_jump_target(int jump_block, int target_block)
{
  if ( jump_block )
  {
    ((SdsSourceFlowBlock *)jump_block)->branch_target = (SdsSourceFlowBlock *)target_block;
    add_predecessors(target_block, 1);
  }
}
