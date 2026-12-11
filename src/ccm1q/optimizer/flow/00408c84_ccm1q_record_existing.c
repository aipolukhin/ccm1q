/* 00408c84. Mark the block as a jump record and clear its target or pending label list. */
#include "ccm1q_raw.h"
int __cdecl ccm1q_record_existing(int block) __asm__("FUN_00408c84");

int __cdecl ccm1q_record_existing(int block)
{
  *(_BYTE *)(block + 36) = 2;
  *(_DWORD *)(block + 4) |= 8u;
  *(_DWORD *)(block + 44) = 0;
  return block;
}
