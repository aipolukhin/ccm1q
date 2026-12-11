/* Inverse of bv_and (00410eb7), from its code: each word of the destination ANDed with the
   source's (equal chunk shapes, else the template error).  So the destination before has
   the after's bits where the source has its bits, any where it has not
   (inv_bv_and_member reads one: its words in chain order). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_and_member(const unsigned int *destination, const unsigned int *source, const unsigned int *before)
{
  unsigned int k;
  for ( ; destination; destination = (const unsigned int *)destination[0], source = (const unsigned int *)source[0] )
    for ( k = 0; k < destination[1]; ++k, ++before )
      if ( (*before & source[2 + k]) != destination[2 + k] )
        return 0;
  return 1;
}
