/* Inverse of bv_count_bits (00411537), from its code: the set bits of every chunk's words
   (word 1 the count, from word 2) counted.  So a value has as preimages the bitmaps of
   that many set bits (the family); the value is read by the same count (the compiler's
   population count, __builtin_popcount): inv_bv_count_bits_holds, 1 when it is the call's,
   0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_bv_count_bits_holds(const unsigned int *bitmap, int value)
{
  int bits = 0;
  unsigned int k;
  for ( ; bitmap; bitmap = (const unsigned int *)bitmap[0] )
    for ( k = 0; k < bitmap[1]; ++k )
      bits += __builtin_popcount(bitmap[2 + k]);
  return value == bits;
}
