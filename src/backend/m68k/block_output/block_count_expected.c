#include "compiler_abi.h"
int __cdecl block_count_expected(SdsBasicBlock *block);

int __cdecl block_count_expected(SdsBasicBlock *block)
{
  if ( (block->flags & 0x20) != 0 )
    return 0;
  if ( (block->flags & 2) != 0 )
    return block->incoming_branches == 0;
  return block->incoming_branches == 1;
}
