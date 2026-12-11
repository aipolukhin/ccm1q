/* 0040a35d block_is_empty (READ: the block has no code (+4 flag 0x10 clear: bbc_hascode sets it)) */
#include "ccm1q_raw.h"
BOOL __cdecl block_is_empty(int block) __asm__("FUN_0040a35d");

BOOL __cdecl block_is_empty(int block)
{
  return (*(_BYTE *)(block + 4) & 0x10) == 0;
}
