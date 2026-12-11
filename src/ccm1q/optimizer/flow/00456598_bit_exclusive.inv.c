/* Inverse of bit_exclusive (00456598), from its code: no bitmap at +0x54: 0; else a copy
   (bv_new, bv_cpy) without the bit (bv_set 0) ANDed with the other's bitmap (+0x64,
   bv_and_any): 0 when anything is left, else 1; the copy freed.  So the value is read by
   the same words without a copy (inv_bit_exclusive_holds; the copy only memory). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bit_exclusive_holds(const unsigned int *record, unsigned int bit, const unsigned int *other, int value)
{
  const unsigned int *a = (const unsigned int *)record[21], *b = (const unsigned int *)other[25];
  unsigned int k, word = 0;
  if ( !a )
    return value == 0;
  for ( ; a && b; a = (const unsigned int *)a[0], b = (const unsigned int *)b[0] )
    for ( k = 0; k < a[1]; ++k, ++word )
    {
      unsigned int bits = a[2 + k];
      if ( word == bit >> 5 )
        bits &= ~(1u << (bit & 31));
      if ( bits & b[2 + k] )
        return value == 0;
    }
  return value == 1;
}
