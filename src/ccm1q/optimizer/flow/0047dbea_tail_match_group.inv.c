/* Inverse of tail_match_group (0047dbea), from its code: the first group of the list
   (DAT_004b9ccc) of the block (+4); none: a new one (pool_alloc_12) with no matches (+8),
   put after every group whose block's +0x38 is greater.  So the value gives, by ways: (1)
   found (the first of the block); (2) made (no matches, the groups before it greater, the
   next not, none of the block after it).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *tail_match_groups_inverse __asm__("DAT_004b9ccc");

int inv_tail_match_group(const unsigned char *block, const unsigned int *value)
{
  const unsigned int *at;
  int ways = 0, greater = 1;
  for ( at = tail_match_groups_inverse; at && at != value; at = (const unsigned int *)at[0] )
  {
    if ( (const unsigned char *)at[1] == block )
      return 0;
    greater = greater && *(const unsigned int *)((const unsigned char *)at[1] + 56) > *(const unsigned int *)(block + 56);
  }
  if ( at != value || (const unsigned char *)value[1] != block )
    return 0;
  ways |= 1;
  if ( !value[2] && greater && (!value[0] || !(*(const unsigned int *)((const unsigned char *)((const unsigned int *)value[0])[1] + 56) > *(const unsigned int *)(block + 56))) )
  {
    for ( at = (const unsigned int *)value[0]; at && (const unsigned char *)at[1] != block; at = (const unsigned int *)at[0] )
      ;
    if ( !at )
      ways |= 2;
  }
  return ways;
}
