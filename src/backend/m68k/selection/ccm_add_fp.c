#include "float_arithmetic.h"

int ccm_add_fp(unsigned int *output, const unsigned int *first, const unsigned int *second)
{
  SdsFloatRecord left, right, saved;
  unsigned int low_word;

  if (!nonzero((unsigned int *)first)) {
    low_word = second[1];
    output[0] = second[0];
    output[1] = low_word;
    return (int)low_word;
  }
  if (!nonzero((unsigned int *)second)) {
    low_word = first[1];
    output[0] = first[0];
    output[1] = low_word;
    return (int)low_word;
  }
  ccm_decode_fp((int)&left, (int)first);
  ccm_decode_fp((int)&right, (int)second);
  if (right.exponent < left.exponent) {
    copy_float_record(&saved, &left);
    copy_float_record(&left, &right);
    copy_float_record(&right, &saved);
  }

  sds_shift(&left.mantissa_high, (int *)&left.mantissa_low,
            (int)right.exponent - (int)left.exponent, 0);
  left.exponent = right.exponent;
  if (((SDS_FLOAT_ARITHMETIC_FLAGS(left) & SDS_FLOAT_SIGN)
       ^ SDS_FLOAT_ARITHMETIC_FLAGS(right)) & SDS_FLOAT_SIGN) {
    if (right.mantissa_high < left.mantissa_high
        || (right.mantissa_high == left.mantissa_high && right.mantissa_low <= left.mantissa_low)) {
      if (right.mantissa_low > left.mantissa_low) {
        left.mantissa_low -= right.mantissa_low;
        left.mantissa_high -= right.mantissa_high + 1u;
      } else {
        left.mantissa_low -= right.mantissa_low;
        left.mantissa_high -= right.mantissa_high;
      }
    } else {
      if (right.mantissa_low < left.mantissa_low) {
        left.mantissa_low = right.mantissa_low - left.mantissa_low;
        left.mantissa_high = right.mantissa_high - (left.mantissa_high + 1u);
      } else {
        left.mantissa_low = right.mantissa_low - left.mantissa_low;
        left.mantissa_high = right.mantissa_high - left.mantissa_high;
      }
      SDS_FLOAT_ARITHMETIC_FLAGS(left) = (SDS_FLOAT_ARITHMETIC_FLAGS(left) & ~SDS_FLOAT_SIGN)
                                      | (SDS_FLOAT_ARITHMETIC_FLAGS(right) & SDS_FLOAT_SIGN);
    }
  } else if (add64(&left.mantissa_high, &left.mantissa_low,
                   &right.mantissa_high, &right.mantissa_low)) {
    sds_shift(&left.mantissa_high, (int *)&left.mantissa_low, 1, 1);
    left.exponent = (short)(left.exponent + 1);
  }
  return ccm_encode_fp(output, &left);
}
