/* 00429367 allocate_location_symbol (READ: bufd_ptrs symbol of 52 bytes from symbol_pool; class 81, size word 64, the rest 0) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *symbol_pool __asm__("DAT_004a2b24");
int *__cdecl allocate_location_symbol(int *result_slot) __asm__("FUN_00429367");

int *__cdecl allocate_location_symbol(int *result_slot)
{
  int symbol; // [esp+Ch] [ebp-4h]

  *result_slot = bufd_ptrs(symbol_pool, 52);
  symbol = *result_slot;
  *(_DWORD *)symbol = 0;
  *(_DWORD *)(symbol + 4) = 0;
  *(_WORD *)(symbol + 16) = 0;
  *(_DWORD *)(symbol + 12) = 0;
  *(_WORD *)(symbol + 18) = 0;
  *(_BYTE *)(symbol + 21) = 0;
  *(_BYTE *)(symbol + 20) = 81;
  *(_DWORD *)(symbol + 8) = 64;
  *(_BYTE *)(symbol + 24) = 0;
  *(_BYTE *)(symbol + 25) = 0;
  *(_DWORD *)(symbol + 32) = 0;
  *(_BYTE *)(symbol + 48) = 0;
  return result_slot;
}
