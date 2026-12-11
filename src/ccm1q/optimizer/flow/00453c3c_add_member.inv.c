/* Inverse of add_member (00453c3c), from its code: the record's member chunks (+0x10, by
   word 0): the first holding fewer than 24 (none: a new one, allocate_block128_48, put at
   the end) gets the member at its count and the flag byte at +0x68 + count, the count one
   more; the value the chunk.  So the chunk gives, by ways: (1) kept: its count before one
   less, the chunks before it full; (2) new: the last chunk holding the one member, the rest
   full.  The member and flag its last.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_member(const unsigned int *record, const unsigned int *chunk, unsigned int member, unsigned char flag)
{
  const unsigned int *at;
  int ways;
  if ( !chunk[1] || chunk[1] > 24 || chunk[2 + chunk[1] - 1] != member || ((const unsigned char *)chunk)[104 + chunk[1] - 1] != flag )
    return 0;
  for ( at = (const unsigned int *)record[4]; at && at != chunk; at = (const unsigned int *)at[0] )
    if ( at[1] < 24 )
      return 0;
  if ( at != chunk )
    return 0;
  ways = 1;
  if ( chunk[1] == 1 && !chunk[0] )
    ways |= 2;
  return ways;
}
