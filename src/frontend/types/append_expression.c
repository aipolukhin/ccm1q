#include "compiler_abi.h"
#include "flow_blocks.h"

SdsAction *append_expression(SdsSourceFlowBlock *target_block, SdsExpression *appended_tree)
{
  return bb_aen_blk(target_block, appended_tree, 1);
}
