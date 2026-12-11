/* 0040a31f block_ends_in_jump (READ: exit kind 2 or 7) */
#include "ccm1q_raw.h"
BOOL __cdecl block_ends_in_jump(int block) __asm__("FUN_0040a31f");

BOOL __cdecl block_ends_in_jump(int block)
{
  return *(_BYTE *)(block + 36) == 2 || *(_BYTE *)(block + 36) == 7;
}
