/* 004079d5 new_block (READ: allocates a block: exit 1 (fall through), no flags, no target, no predecessors) */
#include "ccm1q_raw.h"
extern void clear_globals_70b8() __asm__("FUN_004078d0");
extern _DWORD __cdecl allocate_flow_block(int *) __asm__("FUN_0042980d");
extern SdsCompilerActionCandidate *__cdecl init_block_tail(int) __asm__("FUN_004078ef");
int new_block() __asm__("FUN_004079d5");

int new_block()
{
  int block; // [esp+Ch] [ebp-8h]
  int allocated_block; // [esp+10h] [ebp-4h] BYREF

  clear_globals_70b8();
  allocate_flow_block(&allocated_block);
  block = allocated_block;
  *(_DWORD *)(allocated_block + 8) = 0;
  *(_DWORD *)(block + 12) = 0;
  *(_BYTE *)(block + 36) = 1;
  *(_DWORD *)(block + 4) = 0;
  *(_DWORD *)block = 0;
  *(_DWORD *)(block + 40) = 0;
  init_block_tail(allocated_block);
  *(_DWORD *)(block + 24) = 0;
  *(_DWORD *)(block + 28) = 0;
  return allocated_block;
}
