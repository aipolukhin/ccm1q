/* 00407dff append_expression (READ: bb_aen_blk(block, tree, 1): the tree as the block's last expression action) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate *__cdecl bb_aen_blk(int, int, int) __asm__("FUN_00407e21");
SdsCompilerActionCandidate *__cdecl append_expression(int target_block, int appended_tree) __asm__("FUN_00407dff");

SdsCompilerActionCandidate *__cdecl append_expression(int target_block, int appended_tree)
{
  return bb_aen_blk(target_block, appended_tree, 1);
}
