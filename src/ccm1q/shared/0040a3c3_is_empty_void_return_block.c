/* 0040a3c3 is_empty_void_return_block (READ: a block without code (+4 flag 0x10 clear) whose exit is a return (+0x24 kind 4, bb_eret) without a value (+0x30 none)) */
#include "ccm1q_raw.h"
BOOL __cdecl is_empty_void_return_block(int block) __asm__("FUN_0040a3c3");

BOOL __cdecl is_empty_void_return_block(int block)
{
  return (*(_BYTE *)(block + 4) & 0x10) == 0 && *(_BYTE *)(block + 36) == 4 && !*(_DWORD *)(block + 48);
}
