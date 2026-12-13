/* Unpack the high word followed by the low word of an IEEE binary64 value. */
#include "float_arithmetic.h"

void ccm_decode_fp(SdsFloatRecord *record, const unsigned int words[2])
{
  enum { EXPONENT_BIAS = 1023, SPECIAL_EXPONENT = 2047 };
  unsigned int high = words[0];
  unsigned int low = words[1];
  unsigned int exponent = (high >> 20) & SPECIAL_EXPONENT;

  record->flags &= ~(SDS_FLOAT_SIGN | SDS_FLOAT_INFINITY | SDS_FLOAT_NAN_MASK);
  record->flags |= high >> 31;
  record->mantissa_high = ((high & 0x000fffffu) << 11) | (low >> 21);
  record->mantissa_low = low << 11;
  record->exponent = exponent;

  if ( exponent == SPECIAL_EXPONENT )
  {
    if ( record->mantissa_high & 0x40000000u )
      record->flags |= SDS_FLOAT_QUIET_NAN;
    else if ( record->mantissa_high || record->mantissa_low )
      record->flags |= SDS_FLOAT_SIGNALING_NAN;
    else
      record->flags |= SDS_FLOAT_INFINITY;
  }
  else if ( exponent )
  {
    record->mantissa_high |= 0x80000000u;
    record->exponent = (int)exponent - EXPONENT_BIAS;
  }
  else if ( record->mantissa_high || record->mantissa_low )
  {
    record->exponent = 1 - EXPONENT_BIAS;
  }
}
