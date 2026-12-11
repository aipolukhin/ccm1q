/* 004944d7 double_to_integer (READ: a floating constant to an integer constant (backend_convert_expression_type, a plain floating constant converted to an integer or enum type): the double unpacked (ccm_decode_fp into ccm_fp_record16), the magnitude the mantissa hi shifted right by 31 - exponent (0 past 31: |x| < 1; all ones for an exponent above 31, infinities and NaNs), negated with the sign flag, stored into the destination word and returned. Its unpacked record typed in the owned IDB (the original compiler trace BINARY: ccm_decode_fp writes the 16-byte record). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
#include "float_record.h"
extern int __cdecl ccm_decode_fp(int, int) __asm__("FUN_00494d60");
unsigned int __cdecl double_to_integer(unsigned int *destination, const unsigned int *words) __asm__("FUN_004944d7");

unsigned int __cdecl double_to_integer(unsigned int *destination, const unsigned int *words)
{
  unsigned int result; // eax
  SdsFloatRecord unpacked = {0};
  unsigned int magnitude; // [esp+1Ch] [ebp-8h]
  int right_shift; // [esp+20h] [ebp-4h]

  ccm_decode_fp((int)&unpacked, (int)words);
  right_shift = 31 - unpacked.exponent;
  if ( right_shift >= 0 )
  {
    if ( right_shift < 32 )
      magnitude = unpacked.mantissa_high >> right_shift;
    else
      magnitude = 0;
  }
  else
  {
    magnitude = -1;
  }
  if ( (unpacked.flags & 1) != 0 )
  {
    result = -magnitude;
    *destination = -magnitude;
  }
  else
  {
    result = magnitude;
    *destination = magnitude;
  }
  return result;
}
