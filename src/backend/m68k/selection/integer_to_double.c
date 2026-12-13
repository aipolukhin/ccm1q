#include "compiler_abi.h"
#include "float_record.h"
extern int ccm_encode_fp(unsigned int *destination, SdsFloatRecord *record);
int integer_to_double(unsigned int *destination, int integer, int signed_value)
{
  /* sets the four flag bits read by ccm1q_encode_pair. */
  SdsFloatRecord unpacked = {.mantissa_high = (unsigned int)integer, .exponent = 31};
  if ( signed_value && integer < 0 )
  {
    unpacked.mantissa_high = 0u - (unsigned int)integer;
    unpacked.flags = SDS_FLOAT_SIGN;
  }
  return ccm_encode_fp(destination, &unpacked);
}
