/* Inverse of bv_sub (0041105a), from its code: each word of the destination without the
   source's bits.  So the destination before has the after's bits where the source has
   none, any where it has (inv_bv_sub_member reads one). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_sub_member(const unsigned int *destination, const unsigned int *source, const unsigned int *before)
{
  unsigned int k;
  for ( ; destination; destination = (const unsigned int *)destination[0], source = (const unsigned int *)source[0] )
    for ( k = 0; k < destination[1]; ++k, ++before )
      if ( (*before & ~source[2 + k]) != destination[2 + k] )
        return 0;
  return 1;
}
