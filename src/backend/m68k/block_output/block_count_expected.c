#include "compiler_abi.h"
#include "ir_action_codes.h"

int block_count_expected(SdsBasicBlock *block)
{
  if ( (block->flags & SDS_BLOCK_PRESERVE_ENTRY) != 0 )
    return 0;
  if ( (block->flags & SDS_BLOCK_NO_FALL_THROUGH_ENTRY) != 0 )
    return block->incoming_branches == 0;
  return block->incoming_branches == 1;
}
