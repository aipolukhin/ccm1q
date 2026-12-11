/* Inverse of set_tagged_word (00452af5), from its code: the record's +4 word set to the
   word's low 28 bits with the tag's low 3 bits at bit 28, the value it.  So the value
   (bit 31 clear, the record's +4 it) gives the tag's low 3 bits (*tag) and the word's low
   28 bits (*low); the tag's other bits and the word's top 4 are any (the family).  1 when
   the value is such a word, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_set_tagged_word(const unsigned int *record, unsigned int value, unsigned int *tag, unsigned int *low)
{
  if ( (value & 0x80000000u) || record[1] != value )
    return 0;
  *tag = value >> 28, *low = value & 0x0fffffffu;
  return 1;
}
