#include "compiler_abi.h"
extern SdsAction *__cdecl bb_aen_blk(int, int, int);
SdsAction *__cdecl append_expression(int target_block, int appended_tree);

SdsAction *__cdecl append_expression(int target_block, int appended_tree)
{
  return bb_aen_blk(target_block, appended_tree, 1);
}
