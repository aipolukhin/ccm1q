#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

int is_empty_jump_block(const SdsSourceFlowBlock *block)
{
  return block_is_empty(block) && block_ends_in_jump(block);
}
