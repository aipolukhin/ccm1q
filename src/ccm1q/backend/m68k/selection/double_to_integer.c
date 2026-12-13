#include "compiler_abi.h"
#include "float_record.h"
extern int __cdecl ccm_decode_fp(int, int);
unsigned int __cdecl double_to_integer(unsigned int *destination, const unsigned int *words);

unsigned int __cdecl double_to_integer(unsigned int *destination, const unsigned int *words)
{
  unsigned int result;
  SdsFloatRecord unpacked = {0};
  unsigned int magnitude;
  int right_shift;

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
