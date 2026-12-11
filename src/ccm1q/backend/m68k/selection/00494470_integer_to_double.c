/* 00494470 integer_to_double (READ: an integer constant to a floating constant (backend_convert_expression_type, a constant converted to float/double/long double): the unpacked number (ccm_fp_record16) of the integer (negated with the sign flag when signed and negative), exponent 31, flags' bits 1-3 cleared, encoded (ccm_encode_fp) into the destination words. Its unpacked record typed in the owned IDB (the original compiler trace BINARY: ccm_encode_fp reads the 16-byte record). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
#include "float_record.h"
extern int __cdecl ccm_encode_fp(unsigned int *destination, SdsFloatRecord *record) __asm__("FUN_004945a0");
int __cdecl integer_to_double(unsigned int *destination, int integer, int signed_value) __asm__("FUN_00494470");

int __cdecl integer_to_double(unsigned int *destination, int integer, int signed_value)
{
  /* 00494479–004944b9 sets the four flag bits read by 00494eb3. */
  SdsFloatRecord unpacked = {.mantissa_high = (unsigned int)integer, .exponent = 31};
  if ( signed_value && integer < 0 )
  {
    unpacked.mantissa_high = 0u - (unsigned int)integer;
    unpacked.flags = SDS_FLOAT_SIGN;
  }
  return ccm_encode_fp(destination, &unpacked);
}
