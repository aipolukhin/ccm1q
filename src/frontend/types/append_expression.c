#include "compiler_abi.h"
extern SdsAction *bb_aen_blk(int, int, int);
SdsAction *append_expression(int target_block, int appended_tree)
{
  return bb_aen_blk(target_block, appended_tree, 1);
}
