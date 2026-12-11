/* 0040a386 is_empty_jump_block (READ: no code (+4 flag 0x10 clear) and its exit a jump (2 or 7)) */
#include "ccm1q_raw.h"
extern BOOL __cdecl block_ends_in_jump(int a1) __asm__("FUN_0040a31f");
BOOL __cdecl is_empty_jump_block(int block) __asm__("FUN_0040a386");

BOOL __cdecl is_empty_jump_block(int block)
{
  return (*(_BYTE *)(block + 4) & 0x10) == 0 && block_ends_in_jump(block);
}
