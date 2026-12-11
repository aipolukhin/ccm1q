/* Inverse of add_type_base_word (00494104), from its code: the bits given or'ed into the
   header's word +0x0a; for a struct-like kind (the bits' low nibble 9..12) or flag 0x4000
   after it: a count (+2) of 64 or more refuses (0), else the word given appended when it is
   nonzero or flag 0x4000 is set; another header has its trailing empty derivation words
   dropped: one for its high mode (bits 11..13: 2, 3 one word, 1 two) when the last word is
   0, which clears that mode for the next step, then one for its low mode (bits 8..10) the
   same way; the value 1.  So the word before is the word after with the bits given any
   (care / bits), and the count before is the count after, less the appended word, or plus
   the dropped empty words (the words past the count after 0): up to three counts, checked
   by the steps (inv_add_type_base_word: the counts' number in counts[3] with the word's care
   and bits, 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
static int mode_words(unsigned int mode)
{
  return mode == 2 || mode == 3 ? 1 : mode == 1 ? 2 : 0;
}
int inv_add_type_base_word(const unsigned char *header, const unsigned int *words, unsigned short bits, unsigned int word, int value, int *counts,
                           unsigned short *care, unsigned short *flag_bits)
{
  unsigned short w = *(const unsigned short *)(header + 10);
  int count = header[2], n = 0, k, c;
  if ( (w & bits) != bits )
    return 0;
  *care = (unsigned short)~bits, *flag_bits = (unsigned short)(w & ~bits);
  if ( ((bits & 15) >= 9 && (bits & 15) <= 12) || (w & 0x4000) )
  {
    if ( !value )
    {
      if ( count >= 64 )
        counts[n++] = count;
      return n;
    }
    if ( value != 1 )
      return 0;
    if ( word || (w & 0x4000) )
    {
      if ( count >= 1 && count - 1 < 64 && words[count - 1] == word )
        counts[n++] = count - 1;
    }
    else if ( count < 64 )
      counts[n++] = count;
    return n;
  }
  if ( value != 1 )
    return 0;
  for ( k = 0; k <= 2; ++k )   /* (a count before k more, the k words past now 0: the steps from it) */
  {
    unsigned int high = (w >> 11) & 7;
    int j, ok = 1;
    for ( j = 0; j < k; ++j )
      ok &= !words[count + j];
    if ( !ok )
      continue;
    c = count + k;
    if ( mode_words(high) )
    {
      if ( !words[c - 1] )
        --c, high = 0;
    }
    else
      high = 0;
    if ( !high && mode_words((w >> 8) & 7) && !words[c - 1] )
      --c;
    if ( c == count )
      counts[n++] = count + k;
  }
  return n;
}
