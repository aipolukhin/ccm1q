/* Inverse of bv_cpy (004113a6), from its code: the source's words copied over the
   destination's chunk by chunk (equal chunk counts and word counts, else the template
   error).  So the destination before any (its words lost); after equal to the source: 1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_cpy(const unsigned int *destination, const unsigned int *source)
{
  for ( ; destination; destination = (const unsigned int *)destination[0], source = (const unsigned int *)source[0] )
    if ( !source || source[1] != destination[1] || memcmp(destination + 2, source + 2, 4 * destination[1]) )
      return 0;
  return !source;
}
