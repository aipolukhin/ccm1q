/* Inverse of has_unmarked_member (00454120), from its code: along the member chunks
   (+0x10, by word 0; a signed count +4, the members from +8) whether one member has no
   bit 4 at +5.  So the value is read by the same walk (inv_has_unmarked_member_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_has_unmarked_member_holds(const unsigned int *record, int value)
{
  const unsigned int *chunk;
  int j;
  for ( chunk = (const unsigned int *)record[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( !(((const unsigned char *)chunk[2 + j])[5] & 4) )
        return value == 1;
  return value == 0;
}
