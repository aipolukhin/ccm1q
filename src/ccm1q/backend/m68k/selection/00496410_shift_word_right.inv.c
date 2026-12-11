/* Inverse of shift_word_right (00496410), from its code: the bit 0 of the word the value; a
   count below 32 (taken mod 32 by the machine's shift) the word shifted right by it, the top
   bit set when fill_top is nonzero; 32 and above the word 0.  So the word after, the count, the
   fill and the value give the word before as care/bits: its bits from the count up the word
   after's from 0, bit 0 the value, the others free (the count 0: the word after itself, its top
   bit free under the fill) (inv_shift_word_right: 1, or 0 when the word after has bits the
   shift cannot give). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_shift_word_right(unsigned int after, int count, int fill_top, int value, InvShiftedWord *before)
{
  unsigned int top = fill_top ? 0x80000000u : 0;
  int s = count & 31;
  if ( value != 0 && value != 1 )
    return 0;
  if ( count >= 32 )
  {
    before->care = 1, before->bits = (unsigned int)value;
    return after == 0;
  }
  if ( !s )
  {
    if ( (after & 0x80000000u) < top || (after & 1) != (unsigned int)value )
      return 0;
    before->care = fill_top ? 0x7fffffffu : 0xffffffffu, before->bits = after & before->care;
    return 1;
  }
  if ( (after & 0x80000000u) != top || (after & 0x7fffffffu) >> (32 - s) )
    return 0;   /* (the s top bits the shift clears, the top one the fill's) */
  before->care = ~((1u << s) - 1) | 1, before->bits = (after << s) | (unsigned int)value;
  return 1;
}
