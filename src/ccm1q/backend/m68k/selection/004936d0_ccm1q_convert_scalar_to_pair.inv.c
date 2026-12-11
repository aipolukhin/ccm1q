/* Inverse of ccm1q_convert_scalar_to_pair (004936d0), from its code: the float decoded
   (decode_scalar: sign, exponent, the mantissa in hi bits 30..8 with the implicit bit for
   a normal one), lo cleared, then encode_pair.  So per the double's fields: an infinity
   or NaN (exponent 0x7ff) the float of that sign and mantissa (its top 20 bits and the
   low word's top 3; the rest 0); +0 both float zeros; another exponent e the float of
   exponent e - 1023 + 127, and for e - 1023 = -126 also the denormal of that mantissa
   (the implicit bit is dropped); the quiet NaN without other mantissa bits comes back
   from encode_pair's all-ones replacement: their number (0..2). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm1q_convert_scalar_to_pair(const unsigned int *words, unsigned int *floats)
{
  unsigned int d0 = words[0], d1 = words[1], sign = d0 & 0x80000000u, e = d0 >> 20 & 0x7ff;
  unsigned int mantissa = (d0 & 0xfffff) << 3 | d1 >> 29;
  int exponent, n = 0;
  if ( e == 0x7ff && (d0 & 0x7ffff) == 0x7ffff && d1 == 0xffffffffu )
  {
    /* encode_pair's zero-mantissa replacement: the quiet NaN with no other mantissa bit */
    if ( d0 >> 19 & 1 )
      floats[n++] = sign | 0x7fc00000u;
    return n;
  }
  if ( d1 & 0x1fffffff )
    return 0;
  if ( e == 0x7ff )
  {
    floats[n++] = sign | 0x7f800000u | mantissa;
    return n;
  }
  if ( !d0 && !d1 )
  {
    floats[n++] = 0, floats[n++] = 0x80000000u;
    return n;
  }
  exponent = (int)e - 1023;
  if ( exponent >= -126 && exponent <= 127 )
    floats[n++] = sign | (unsigned int)(exponent + 127) << 23 | mantissa;
  if ( exponent == -126 && mantissa )
    floats[n++] = sign | mantissa;
  return n;
}
