/* Inverse of add_type_derivation_word (00493f3b), from its code: the words a kind takes (2, 3:
   one; 1: two; else none); a header with both derivation modes set (word +0x0a bits 8..10
   and 11..13) takes at least one, refuses (0) when its count (+2) would reach 64, else sets
   flag 0x4000 and appends the word with the kind in bits 28..30 (and member_pointer_index so
   for two), then a 0; another header gets the kind in the first free mode (bits 8..10 when
   they are 0, else 11..13) and the words appended without the kind, then a 0; the value 1.
   So the header before is the one after with the count less the words appended and: the
   same (refused); flag 0x4000 any (the first case); the kind's mode bits 0 (the second).  A
   header after may have up to four such befores (inv_add_type_derivation_word: their number,
   the +0x0a words and counts in out[4]; 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int member_pointer_index_derivation __asm__("DAT_004be88c");
int inv_add_type_derivation_word(const unsigned char *header, const unsigned int *words, int kind, unsigned int word, int value, InvDerivationWordBefore *out)
{
  unsigned short w = *(const unsigned short *)(header + 10);
  int words_kind = kind == 2 || kind == 3 ? 1 : kind == 1 ? 2 : 0, n = 0, count = header[2], take;
  unsigned int low = (w >> 8) & 7, high = (w >> 11) & 7;
  if ( !value )   /* (refused: unchanged, both modes set and no room) */
  {
    take = words_kind ? words_kind : 1;
    if ( low && high && take + count >= 64 )
      out[n].flags_word = w, out[n].count = count, ++n;
    return n;
  }
  if ( value != 1 )
    return 0;
  /* both modes set: flag 0x4000 now, the words with the kind */
  take = words_kind ? words_kind : 1;
  if ( low && high && (w & 0x4000) && count >= take && count < 64 && !words[count]
       && words[count - take] == (word | ((unsigned int)kind << 28))
       && (take < 2 || words[count - 1] == (member_pointer_index_derivation | ((unsigned int)kind << 28))) )
  {
    out[n].flags_word = w, out[n].count = count - take, ++n;
    out[n].flags_word = w & ~0x4000, out[n].count = count - take, ++n;
  }
  /* one mode free: the kind there, the plain words */
  if ( count >= words_kind && (!words_kind || (!words[count] && words[count - words_kind] == word
                                               && (words_kind < 2 || words[count - 1] == member_pointer_index_derivation))) )
  {
    /* the kind in bits 8..10 (they were 0: the before had no low mode, so not both) */
    if ( low == ((unsigned int)kind & 7) && ((unsigned int)kind & ~7u) == 0 )
      out[n].flags_word = w & ~0x700, out[n].count = count - words_kind, ++n;
    /* the kind in bits 11..13 (the low mode set and the high one 0 before) */
    if ( low && high == (unsigned int)kind && !(((unsigned int)kind << 11) & ~0x3800u) )
      out[n].flags_word = w & ~0x3800, out[n].count = count - words_kind, ++n;
  }
  return n;
}
