/* 0040a454 falls_into (READ: the block's next block (+0) is the other) */
#include "ccm1q_raw.h"
BOOL __cdecl falls_into(_DWORD *block, int next_block) __asm__("FUN_0040a454");

BOOL __cdecl falls_into(_DWORD *block, int next_block)
{
  return *block == next_block;
}
