/* 0040a2b2 block_count_expected (READ: a block's +8 count 0 (flag 2) or 1 (no flag 0x20)) */
#include "ccm1q_raw.h"
int __cdecl block_count_expected(SdsCompilerBlockCandidate *block) __asm__("FUN_0040a2b2");

int __cdecl block_count_expected(SdsCompilerBlockCandidate *block)
{
  if ( (block->flags_04 & 0x20) != 0 )
    return 0;
  if ( (block->flags_04 & 2) != 0 )
    return block->incoming_branches_08 == 0;
  return block->incoming_branches_08 == 1;
}
