/* Inverse of sds_shift (00494950), from its code: (high, low) shifted right by the count
   (from 32 the low takes the high, then the rest of the count; from 64 both 0), the high's
   top bit the fill; the value the low's bit 0 before.  So the words before have the bits
   that moved back in place, the bits shifted out free but the low's bit 0 (the value);
   0 when the words after are not a shift's (the bits it zeroes, the fill). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_sds_shift(unsigned int high_after, unsigned int low_after, int count, int fill, int value, InvWordPair *before)
{
  unsigned int top = fill ? 0x80000000u : 0;
  before->high_free = 0, before->low_free = 0;
  if ( count < 32 )
  {
    if ( count <= 0 )
      before->high = high_after, before->low = low_after;
    else
    {
      if ( high_after >> 31 != top >> 31 || (high_after & 0x7fffffff) >> (32 - count) )
        return 0;
      before->high = high_after << count | low_after >> (32 - count);
      before->low = low_after << count;
      before->low_free = (1u << count) - 1;
    }
  }
  else if ( count == 32 )
  {
    if ( high_after )
      return 0;
    before->high = low_after, before->low = 0, before->low_free = 0xffffffffu;
  }
  else if ( count < 64 )
  {
    int rest = count - 32;
    if ( high_after != top || low_after >> (32 - rest) )
      return 0;
    before->high = low_after << rest, before->high_free = (1u << rest) - 1;
    before->low = 0, before->low_free = 0xffffffffu;
  }
  else
  {
    if ( high_after || low_after )
      return 0;
    before->high = 0, before->low = 0, before->high_free = before->low_free = 0xffffffffu;
  }
  /* bit 0 of the low before is the value */
  if ( before->low_free & 1 )
    before->low_free &= ~1u, before->low |= (unsigned int)(value & 1);
  else if ( (int)(before->low & 1) != (value & 1) )
    return 0;
  before->high &= ~before->high_free, before->low &= ~before->low_free;
  return 1;
}
