#include "compiler_abi.h"
extern SdsAction *__cdecl bb_aen_blk(int, int, int);
extern int current_block;
SdsAction *__cdecl add_statement_expression(int statement_tree);

SdsAction *__cdecl add_statement_expression(int statement_tree)
{
  return bb_aen_blk(current_block, statement_tree, 1);
}
