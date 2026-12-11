/* 00494c81. Divide the internal two-word significands and write the quotient words. */
#include "ccm1q_raw.h"
extern BOOL __cdecl sds_shift_left(int a1, int *a2, int a3, int a4) __asm__("FUN_004949f6");
void __cdecl divide64(_DWORD *remainder_high, int *remainder_low, int quotient_high, int *quotient_low, _DWORD *divisor_high, _DWORD *divisor_low) __asm__("FUN_00494c81");

void __cdecl divide64(_DWORD *remainder_high, int *remainder_low, int quotient_high, int *quotient_low, _DWORD *divisor_high, _DWORD *divisor_low)
{
  BOOL quotient_carry; // eax
  int step; // [esp+Ch] [ebp-4h]

  for ( step = 0; step < 64; ++step )
  {
    quotient_carry = sds_shift_left(quotient_high, quotient_low, 1, 0);
    if ( sds_shift_left((int)remainder_high, remainder_low, 1, quotient_carry) || *divisor_high < *remainder_high || *divisor_high == *remainder_high && *divisor_low <= (unsigned int)*remainder_low )
    {
      if ( *divisor_low > (unsigned int)*remainder_low )
      {
        *remainder_low -= *divisor_low;
        *remainder_high -= *divisor_high + 1;
      }
      else
      {
        *remainder_low -= *divisor_low;
        *remainder_high -= *divisor_high;
      }
      ++*quotient_low;
    }
  }
}
