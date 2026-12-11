/* Inverse of ccm_lowest_set_bit (0046f210), from its code: the index of the lowest set bit
   (the word shifted right and tested 32 times), -1 for 0.  So an index i gives the words
   with bit i set and the bits below clear (care, bits), -1 the word 0; 0 for other values. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_lowest_set_bit(int index, unsigned int *care, unsigned int *bits)
{
  if ( index == -1 )
    return *care = 0xffffffffu, *bits = 0, 1;
  if ( index < 0 || index > 31 )
    return 0;
  *care = index == 31 ? 0xffffffffu : (2u << index) - 1;
  *bits = 1u << index;
  return 1;
}
