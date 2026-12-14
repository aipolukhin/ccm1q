#include "compiler_abi.h"
#include "flow_blocks.h"

SdsAction *add_statement_expression(int statement_tree)
{
  return bb_aen_blk(current_block, (SdsExpression *)statement_tree, 1);
}
