/* Inverse of ccm_adjust_constant_bits (0048808f), from its code: for a class of 1 byte a
   constant with bit 7 set gets the upper 24 bits set, of 2 bytes with bit 15 the upper 16;
   else (and for other sizes) it stays.  So for the size: a value with that bit set (and
   the upper bits set) comes from the constants of its low bits (care), the others only
   from themselves; 0 when the value cannot come out. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_adjust_constant_bits(unsigned int value, int size, unsigned int *care, unsigned int *bits)
{
  unsigned int sign = size == 1 ? 0x80u : size == 2 ? 0x8000u : 0, low = size == 1 ? 0xffu : 0xffffu;
  *care = 0xffffffffu, *bits = value;
  if ( !sign || !(value & sign) )
    return 1;
  if ( (value & ~low) != ~low )
    return 0;
  *care = low, *bits = value & low;
  return 1;
}
