/* Return 2 for an unordered comparison of encoded floating-point operands. */
#include "float_arithmetic.h"

int ccm_compare_fp(const unsigned int *first, const unsigned int *second)
{
  SdsFloatRecord left, right;
  int direction;
  int left_nonzero, right_nonzero;

  ccm_decode_fp((int)&left, (int)first);
  ccm_decode_fp((int)&right, (int)second);
  if ((SDS_FLOAT_ARITHMETIC_FLAGS(left) & SDS_FLOAT_NAN_MASK)
      || (SDS_FLOAT_ARITHMETIC_FLAGS(right) & SDS_FLOAT_NAN_MASK))
    return 2;
  if (((SDS_FLOAT_ARITHMETIC_FLAGS(left) & SDS_FLOAT_SIGN)
       ^ SDS_FLOAT_ARITHMETIC_FLAGS(right)) & SDS_FLOAT_SIGN) {
    if (left.mantissa_high || left.mantissa_low || right.mantissa_high || right.mantissa_low)
      return (int)(SDS_FLOAT_ARITHMETIC_FLAGS(right) & SDS_FLOAT_SIGN)
           - (int)(SDS_FLOAT_ARITHMETIC_FLAGS(left) & SDS_FLOAT_SIGN);
    return 0;
  }
  direction = (SDS_FLOAT_ARITHMETIC_FLAGS(left) & SDS_FLOAT_SIGN) ? -1 : 1;
  if ((SDS_FLOAT_ARITHMETIC_FLAGS(left) & SDS_FLOAT_INFINITY)
      && (SDS_FLOAT_ARITHMETIC_FLAGS(right) & SDS_FLOAT_INFINITY))
    return 0;
  if (SDS_FLOAT_ARITHMETIC_FLAGS(left) & SDS_FLOAT_INFINITY)
    return direction;
  if (SDS_FLOAT_ARITHMETIC_FLAGS(right) & SDS_FLOAT_INFINITY)
    return -direction;

  left_nonzero = left.mantissa_high || left.mantissa_low;
  right_nonzero = right.mantissa_high || right.mantissa_low;
  if (right_nonzero < left_nonzero)
    return direction;
  if (right_nonzero > left_nonzero)
    return -direction;
  if (!left_nonzero)
    return 0;
  if (right.exponent < left.exponent)
    return direction;
  if (right.exponent > left.exponent)
    return -direction;
  if (right.mantissa_high < left.mantissa_high)
    return direction;
  if (right.mantissa_high > left.mantissa_high)
    return -direction;
  if (right.mantissa_low < left.mantissa_low)
    return direction;
  if (right.mantissa_low > left.mantissa_low)
    return -direction;
  return 0;
}
