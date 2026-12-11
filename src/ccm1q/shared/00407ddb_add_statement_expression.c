/* 00407ddb add_statement_expression (READ: bb_aen_blk(the current block, tree, 1)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate *__cdecl bb_aen_blk(int, int, int) __asm__("FUN_00407e21");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *__cdecl add_statement_expression(int statement_tree) __asm__("FUN_00407ddb");

SdsCompilerActionCandidate *__cdecl add_statement_expression(int statement_tree)
{
  return bb_aen_blk(current_block, statement_tree, 1);
}
