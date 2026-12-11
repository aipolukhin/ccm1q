/* Inverse of bv_test (00410c9c), from its code: the bit's word found down the chunks (word
   counts; past them the template error), the bit by DAT_004a1ed0's mask.  So the bits
   giving a value are those of that value (inv_bv_test_holds reads one); for a value their
   number (__builtin_popcount over the words: inv_bv_test_count). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_test[32] __asm__("DAT_004a1ed0");

int inv_bv_test_holds(const unsigned int *vector, unsigned int bit, int value)
{
  int word = (int)(bit >> 5);
  const unsigned int *chunk = 0;
  while ( vector )
  {
    chunk = vector, word -= (int)vector[1];
    if ( word < 0 )
      break;
    vector = (const unsigned int *)vector[0];
  }
  if ( !vector )
    return -1;
  return ((chunk[word + 2 + chunk[1]] & bit_masks_test[bit & 31]) != 0) == (value != 0);
}

int inv_bv_test_count(const unsigned int *vector, int value)
{
  int set = 0, total = 0;
  unsigned int k;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    for ( k = 0; k < vector[1]; ++k )
      set += __builtin_popcount(vector[2 + k]), total += 32;
  return value ? set : total - set;
}
