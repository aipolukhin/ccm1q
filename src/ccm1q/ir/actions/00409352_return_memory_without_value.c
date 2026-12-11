/* 00409352 return_memory_without_value (READ: statement (a return without a value) and dofunc (the end reached) in a function returning in memory (struct/union): the block's end kind (+0x24) 6 and its flag 8 (+4); the value the block. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
int __cdecl return_memory_without_value(int return_block) __asm__("FUN_00409352");

int __cdecl return_memory_without_value(int return_block)
{
  *(_BYTE *)(return_block + 36) = 6;
  *(_DWORD *)(return_block + 4) |= 8u;
  return return_block;
}
