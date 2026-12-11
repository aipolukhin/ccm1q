/* Inverse of bv_cmp (00411463), from its code: 1 at the first word that differs, 0 when all
   are equal.  So the pairs giving a value are read by that (inv_bv_cmp_holds; a count or
   chunk mismatch: the template error, -1). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_cmp_holds(const unsigned int *first, const unsigned int *second, int value)
{
  for ( ; first; first = (const unsigned int *)first[0], second = (const unsigned int *)second[0] )
  {
    if ( !second || second[1] != first[1] )
      return -1;
    if ( memcmp(first + 2, second + 2, 4 * first[1]) )
      return value == 1;
  }
  return second ? -1 : value == 0;
}
