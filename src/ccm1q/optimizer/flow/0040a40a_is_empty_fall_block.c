/* 0040a40a is_empty_fall_block (READ: no code and its exit a fall-through (1) or none (0)) */
#include "ccm1q_raw.h"
BOOL __cdecl is_empty_fall_block(int block) __asm__("FUN_0040a40a");

BOOL __cdecl is_empty_fall_block(int block)
{
  return (*(_BYTE *)(block + 4) & 0x10) == 0 && (*(_BYTE *)(block + 36) == 1 || !*(_BYTE *)(block + 36));
}
