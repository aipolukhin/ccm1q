#include "compiler_abi.h"
#include "ir_action_codes.h"

int block_is_empty(int block)
{
  return (((const SdsBasicBlock *)block)->flags & SDS_BLOCK_HAS_CODE) == 0;
}
