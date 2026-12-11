/* Inverse of sds_shift_left (004949f6), from its code: (high, low) shifted left by the
   count (from 32 the high takes the low, then the rest; from 64 the high 0), the fill
   word ORed into the low; the value the high's sign bit before.  So the words before have
   the bits that moved back in place; the bits shifted out are free but the high's bit 31
   (the value); a low bit under a set fill bit is free; 0 when the words after are not a
   shift's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_sds_shift_left(unsigned int high_after, unsigned int low_after, int count, unsigned int fill, int value, InvWordPair *before)
{
  before->high_free = 0, before->low_free = 0;
  if ( count < 32 )
  {
    if ( count <= 0 )
      before->high = high_after, before->low = low_after;
    else
    {
      unsigned int shifted_fill = fill >> count;
      if ( (low_after & fill) != fill || ((low_after & ((1u << count) - 1)) & ~fill) )
        return 0;
      before->low = (low_after >> count) | high_after << (32 - count);
      before->low_free = shifted_fill;   /* (bits under the fill) */
      before->high = high_after >> count;
      before->high_free = ~(0xffffffffu >> count);
    }
  }
  else if ( count == 32 )
  {
    if ( low_after )
      return 0;
    before->low = high_after, before->high = 0, before->high_free = 0xffffffffu;
  }
  else if ( count < 64 )
  {
    int rest = count - 32;
    if ( low_after != fill || high_after & ((1u << rest) - 1) )
      return 0;
    before->low = high_after >> rest, before->low_free = ~(0xffffffffu >> rest);
    before->high = 0, before->high_free = 0xffffffffu;
  }
  else
  {
    if ( high_after || low_after )
      return 0;
    before->high = 0, before->low = 0, before->high_free = before->low_free = 0xffffffffu;
  }
  if ( before->high_free & 0x80000000u )
    before->high_free &= 0x7fffffff, before->high |= (unsigned int)(value != 0) << 31;
  else if ( (int)(before->high >> 31) != (value != 0) )
    return 0;
  before->high &= ~before->high_free, before->low &= ~before->low_free;
  return 1;
}
