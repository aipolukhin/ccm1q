/* Inverse of encoded_word_count (004937a0), from its code: the words a type's two derivation
   modes take (bits 8..10 and 11..13 of the header's word +0x0a: 2 or 3 one word, 1 two, else
   none), then for a struct-like kind (low nibble 9..12) or flag 0x4000 the derivation words
   (below the header's count, +2) while their bits 28..30 are not 0, and one more.  So the
   header and words a value comes from are those the rules give it for
   (inv_encoded_word_count_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
static int mode_words(int mode)
{
  return mode == 2 || mode == 3 ? 1 : mode == 1 ? 2 : 0;
}
int inv_encoded_word_count_holds(const unsigned char *header, const unsigned int *words, int value)
{
  unsigned short w = *(const unsigned short *)(header + 10);
  int n = mode_words((w >> 8) & 7) + mode_words((w >> 11) & 7);
  if ( ((w & 15) >= 9 && (w & 15) <= 12) || (w & 0x4000) )
  {
    while ( header[2] > n && ((words[n] >> 28) & 7) )
      ++n;
    ++n;
  }
  return value == n;
}
