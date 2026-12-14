#include "compiler_abi.h"
#include "flow_blocks.h"

SdsAction *append_expression(int target_block, int appended_tree)
{
  return bb_aen_blk((SdsSourceFlowBlock *)target_block, (SdsExpression *)appended_tree, 1);
}
