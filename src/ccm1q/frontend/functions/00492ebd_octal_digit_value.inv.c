/* Inverse of octal_digit_value (00492ebd), from its code: hex_digit_value, a value above 7
   made -1.  So a value 0..7 has hex_digit_value's preimages of it; -1 those of -1 and of
   8..16 (the nine values above 7 it can give); the value is read by hex_digit_value's
   inverse (inv_octal_digit_value_holds: 1 when it is the call's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_octal_digit_value_holds(int c, int value)
{
  int h;
  if ( value >= 0 && value <= 7 )
    return inv_hex_digit_value_holds(c, value);
  if ( value != -1 )
    return 0;
  for ( h = 8; h <= 16; ++h )
    if ( inv_hex_digit_value_holds(c, h) )
      return 1;
  return inv_hex_digit_value_holds(c, -1);
}
