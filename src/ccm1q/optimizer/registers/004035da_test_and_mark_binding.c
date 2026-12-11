/* 004035da test_and_mark_binding (READ: returns the binding's symbol bit 0x20 (+24 -> +20) and sets it) */
#include "ccm1q_raw.h"
int __cdecl test_and_mark_binding(int binding) __asm__("FUN_004035da");

int __cdecl test_and_mark_binding(int binding)
{
  int bit_before; // [esp+Ch] [ebp-4h]

  bit_before = *(_BYTE *)(*(_DWORD *)(binding + 24) + 20) & 0x20;
  *(_BYTE *)(*(_DWORD *)(binding + 24) + 20) |= 0x20u;
  return bit_before;
}
