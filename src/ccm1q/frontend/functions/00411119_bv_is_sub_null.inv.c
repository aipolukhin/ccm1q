/* Inverse of bv_is_sub_null (00411119), from its code: chunk by chunk (equal word counts,
   else the template errors) 0 at the first word of the first bitmap with a bit the second
   lacks, else 1.  The state is not changed, so the value is read by the same rule
   (inv_bv_is_sub_null_holds: 1 when it is the call's, 0 not, -1 for the bitmaps the
   template errors stop). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_bv_is_sub_null_holds(const unsigned int *first, const unsigned int *second, int value)
{
  unsigned int k;
  for ( ; first; first = (const unsigned int *)first[0], second = (const unsigned int *)second[0] )
  {
    if ( !second || first[1] != second[1] )
      return -1;
    for ( k = 0; k < first[1]; ++k )
      if ( first[2 + k] & ~second[2 + k] )
        return value == 0;
  }
  return second ? -1 : value == 1;
}
