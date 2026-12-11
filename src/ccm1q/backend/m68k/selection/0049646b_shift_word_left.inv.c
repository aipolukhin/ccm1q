/* Inverse of shift_word_left (0049646b), from its code: the word's top bit the value; a count
   below 32 (taken mod 32 by the machine's shift) the word shifted left by it with the fill
   ORed in; 32 and above the word 0.  So the word after, the count, the fill and the value give
   the word before as care/bits: its bits up to 31 - count the word after's from the count up
   where the fill has no bit, its top bit the value, the others free (inv_shift_word_left: 1,
   or 0 when the word after lacks a fill bit or its low count bits are not the fill's). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_shift_word_left(unsigned int after, int count, unsigned int fill, int value, InvShiftedWord *before)
{
  unsigned int top = (unsigned int)value << 31, low_mask, care;
  int s = count & 31;
  if ( value != 0 && value != 1 )
    return 0;
  if ( count >= 32 )
  {
    before->care = 0x80000000u, before->bits = top;
    return after == 0;
  }
  low_mask = s ? (1u << s) - 1 : 0;
  if ( (after & fill) != fill || (after & low_mask) != (fill & low_mask) )
    return 0;
  care = ~fill >> s;   /* (before's bit j is after's bit j + s, where the fill leaves it) */
  if ( s )
    care &= ~(0xffffffffu << (32 - s));
  if ( (care & 0x80000000u) && (after >> 31) != (unsigned int)value )
    return 0;
  before->care = care | 0x80000000u, before->bits = ((after >> s) & care) | top;
  return 1;
}
