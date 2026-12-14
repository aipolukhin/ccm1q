#include "compiler_abi.h"
#include "ir_action_codes.h"

int block_ends_in_jump(int);
int is_empty_jump_block(int block)
{
  return (((const SdsBasicBlock *)block)->flags & SDS_BLOCK_HAS_CODE) == 0 && block_ends_in_jump(block);
}
