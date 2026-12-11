/* 00494aa1. Add two unsigned two-word integers and return the carry out of the high word. */
#include "ccm1q_raw.h"
BOOL __cdecl add64(_DWORD *high_part, _DWORD *low_part, _DWORD *addend_high, _DWORD *addend_low) __asm__("FUN_00494aa1");

BOOL __cdecl add64(_DWORD *high_part, _DWORD *low_part, _DWORD *addend_high, _DWORD *addend_low)
{
  BOOL low_carry; // [esp+Ch] [ebp-4h]

  *low_part += *addend_low;
  low_carry = *addend_low > *low_part;
  *high_part += low_carry + *addend_high;
  if ( low_carry )
    return *addend_high >= *high_part;
  else
    return *addend_high > *high_part;
}
