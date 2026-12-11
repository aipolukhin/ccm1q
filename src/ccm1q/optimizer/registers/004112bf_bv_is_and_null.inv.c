/* Inverse of bv_is_and_null (004112bf), from its code: 0 at the first word the two share a
   bit in, 1 when they share none.  So the pairs giving a value are read by that
   (inv_bv_is_and_null_holds; a mismatch -1). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_is_and_null_holds(const unsigned int *first, const unsigned int *second, int value)
{
  unsigned int k;
  for ( ; first; first = (const unsigned int *)first[0], second = (const unsigned int *)second[0] )
  {
    if ( !second || second[1] != first[1] )
      return -1;
    for ( k = 0; k < first[1]; ++k )
      if ( first[2 + k] & second[2 + k] )
        return value == 0;
  }
  return second ? -1 : value == 1;
}
