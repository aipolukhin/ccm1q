#include "float_arithmetic.h"

int ccm_divide_fp(unsigned int *output, const unsigned int *first, const unsigned int *second)
{
  SdsFloatRecord numerator, denominator, result;
  unsigned int remainder_high, remainder_low;
  int carry;

  ccm_decode_fp((int)&numerator, (int)first);
  ccm_decode_fp((int)&denominator, (int)second);
  SDS_FLOAT_ARITHMETIC_FLAGS(result) = (SDS_FLOAT_ARITHMETIC_FLAGS(result) & ~SDS_FLOAT_SIGN)
      | ((SDS_FLOAT_ARITHMETIC_FLAGS(numerator) ^ SDS_FLOAT_ARITHMETIC_FLAGS(denominator)) & SDS_FLOAT_SIGN);
  result.exponent = (short)((int)numerator.exponent - (int)denominator.exponent);
  SDS_FLOAT_ARITHMETIC_FLAGS(result) &= ~SDS_FLOAT_INFINITY;
  SDS_FLOAT_ARITHMETIC_FLAGS(result) &= ~SDS_FLOAT_NAN_MASK;
  result.mantissa_low = 0;
  result.mantissa_high = 0;

  remainder_high = numerator.mantissa_high;
  remainder_low = numerator.mantissa_low;
  carry = sds_shift(&remainder_high, (int *)&remainder_low, 1, 0);
  sds_shift(&result.mantissa_high, (int *)&result.mantissa_low, 1, carry);
  result.exponent = (short)(result.exponent + 1);
  divide64(&remainder_high, (int *)&remainder_low, (int)&result.mantissa_high,
           (int *)&result.mantissa_low, &denominator.mantissa_high, &denominator.mantissa_low);
  result.exponent = (short)(result.exponent - 1);
  return ccm_encode_fp(output, &result);
}
