/* Inverse of add_related_index (00461a68), from its code: the first chunk of the use's
   record list (+0x1c) holding fewer than 6 (or, none, a new one: allocate_block32_54,
   pushed, its count 0) gets the index at its count, the count one more; the value the
   chunk.  So the chunk gives, by ways: (1) kept: its count before one less (below 6), the
   chunks before it full; (2) new: the list's head holding the one index, the rest full;
   the list before its next.  The index its last entry.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_related_index(const unsigned int *use, const unsigned int *chunk, unsigned int index)
{
  const unsigned int *at;
  int ways = 0;
  if ( (int)chunk[1] < 1 || (int)chunk[1] > 6 || chunk[2 + chunk[1] - 1] != index )
    return 0;
  for ( at = (const unsigned int *)use[7]; at && at != chunk; at = (const unsigned int *)at[0] )
    if ( (int)at[1] < 6 )
      return 0;
  if ( at != chunk )
    return 0;
  ways |= 1;
  if ( (const unsigned int *)use[7] == chunk && chunk[1] == 1 )
  {
    for ( at = (const unsigned int *)chunk[0]; at && (int)at[1] >= 6; at = (const unsigned int *)at[0] )
      ;
    if ( !at )
      ways |= 2;
  }
  return ways;
}
