#include "compiler_abi.h"
extern SdsAction *bb_aen_blk(int, int, int);
extern int current_block;
SdsAction *add_statement_expression(int statement_tree)
{
  return bb_aen_blk(current_block, statement_tree, 1);
}
