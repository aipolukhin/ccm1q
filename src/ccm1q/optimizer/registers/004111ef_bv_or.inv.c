/* Inverse of bv_or (004111ef), from its code: the source's words ORed into the
   destination's chunk by chunk.  So the destination before has the source's bits any and
   the others as after (the after holds the source's bits): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_or(const unsigned int *destination, const unsigned int *source)
{
  unsigned int k;
  for ( ; destination; destination = (const unsigned int *)destination[0], source = (const unsigned int *)source[0] )
  {
    if ( !source || source[1] != destination[1] )
      return 0;
    for ( k = 0; k < destination[1]; ++k )
      if ( (destination[2 + k] & source[2 + k]) != source[2 + k] )
        return 0;
  }
  return !source;
}

/* a destination before (its words in chain order) in the family: its source bits any, the
   rest as after */
int inv_bv_or_member(const unsigned int *destination, const unsigned int *source, const unsigned int *before)
{
  unsigned int k;
  for ( ; destination; destination = (const unsigned int *)destination[0], source = (const unsigned int *)source[0] )
    for ( k = 0; k < destination[1]; ++k, ++before )
      if ( (*before | source[2 + k]) != destination[2 + k] )
        return 0;
  return 1;
}
