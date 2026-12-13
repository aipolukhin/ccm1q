/* Unpack the exponent and high mantissa of an IEEE binary32 value. */
#include "float_arithmetic.h"

void ccm1q_decode_scalar(SdsFloatRecord *record, const unsigned int *source)
{
  enum { EXPONENT_BIAS = 127, SPECIAL_EXPONENT = 255 };
  unsigned int word = *source;
  unsigned int exponent = (word >> 23) & SPECIAL_EXPONENT;

  record->flags &= ~(SDS_FLOAT_SIGN | SDS_FLOAT_INFINITY | SDS_FLOAT_NAN_MASK);
  record->flags |= word >> 31;
  record->mantissa_high = (word & 0x007fffffu) << 8;
  record->exponent = exponent;

  if ( exponent == SPECIAL_EXPONENT )
  {
    if ( record->mantissa_high & 0x40000000u )
      record->flags |= SDS_FLOAT_QUIET_NAN;
    else if ( record->mantissa_high )
      record->flags |= SDS_FLOAT_SIGNALING_NAN;
    else
      record->flags |= SDS_FLOAT_INFINITY;
  }
  else if ( exponent )
  {
    record->mantissa_high |= 0x80000000u;
    record->exponent = (int)exponent - EXPONENT_BIAS;
  }
  else if ( record->mantissa_high )
  {
    record->exponent = 1 - EXPONENT_BIAS;
  }
}
