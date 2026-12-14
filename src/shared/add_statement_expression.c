#include "compiler_abi.h"
#include "ir_actions.h"
#include "flow_blocks.h"

SdsAction *add_statement_expression(SdsExpression *statement_tree)
{
  return bb_aen_blk(current_block, statement_tree, 1);
}
