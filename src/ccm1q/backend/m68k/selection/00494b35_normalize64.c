/* 00494b35 normalize64 (READ: (high, low) shifted left by its leading zeros unless its top bit is set or it is 0; the count its value) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl leading_zeros64(_DWORD, int) __asm__("FUN_0049670d");
extern BOOL __cdecl sds_shift_left(int a1, int *a2, int a3, int a4) __asm__("FUN_004949f6");
int __cdecl normalize64(int high_part, int *low_part) __asm__("FUN_00494b35");

int __cdecl normalize64(int high_part, int *low_part)
{
  int zeros; // [esp+Ch] [ebp-4h]

  if ( *(char *)(high_part + 3) < 0 || !*(_DWORD *)high_part && !*low_part )
    return 0;
  zeros = leading_zeros64(*(_DWORD *)high_part, *low_part);
  sds_shift_left(high_part, low_part, zeros, 0);
  return zeros;
}
