/* Inverse of merge_target_option_bits (00467504), from its code: the matched bits or'ed
   into the first halfword of the target words, the option entry's halfwords at +8 and +10
   into the halfwords at +4 and +6, its words at +12 and +16 into the words at +8 and +12
   (the cpu flags); the halfword at +2 untouched; the value the entry's word at +16.  So
   each word before is any whose bits outside the or'ed ones are the word's now (the or'ed
   bits lost): the words now are the words before or the entry's
   (inv_merge_target_option_bits_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_merge_target_option_bits_holds(const unsigned char *before, const unsigned char *after, const unsigned char *option_entry, unsigned short matched_bits,
                                       int value)
{
  unsigned short b[4], a[4], o[2];
  unsigned int bw[2], aw[2], ow[2];
  memcpy(b, before, 8), memcpy(a, after, 8), memcpy(bw, before + 8, 8), memcpy(aw, after + 8, 8);
  memcpy(o, option_entry + 8, 4), memcpy(ow, option_entry + 12, 8);
  return a[0] == (unsigned short)(b[0] | matched_bits) && a[1] == b[1] && a[2] == (unsigned short)(b[2] | o[0]) && a[3] == (unsigned short)(b[3] | o[1])
         && aw[0] == (bw[0] | ow[0]) && aw[1] == (bw[1] | ow[1]) && value == (int)ow[1];
}
