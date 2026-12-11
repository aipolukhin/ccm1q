/* Inverse of offset_pair_width (0047ac59), from its code: both values less the base
   (unsigned, shifted down by the count when given, mod 32 as the machine's); 8 when both
   fit 8 bits (fits_unsigned), 16 when both fit 16, else 32.  So the value gives the family
   (inv_offset_pair_width_holds: 1 when the arguments give the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_offset_pair_width_holds(int first, int second, int base, int shift, int value)
{
  unsigned int a = (unsigned int)(first - base), b = (unsigned int)(second - base);
  if ( shift )
    a >>= shift & 31, b >>= shift & 31;
  if ( !(a & ~inv_fits_unsigned(8)) && !(b & ~inv_fits_unsigned(8)) )
    return value == 8;
  if ( !(a & ~inv_fits_unsigned(16)) && !(b & ~inv_fits_unsigned(16)) )
    return value == 16;
  return value == 32;
}
