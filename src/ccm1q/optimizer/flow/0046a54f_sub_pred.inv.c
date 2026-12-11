/* Inverse of sub_pred (0046a54f), from its code: in the block's predecessor chunks (+0x60,
   by word 0; a halfword count +4, entries from +8) the first entry of the predecessor
   replaced by the chunk's last, the count one less (none: the template error).  So the
   chunks after give the place: a chunk whose stale slot (at its count) is the moved last
   one: position j either the slot itself (the last removed) or an entry equal to the
   slot; the entry before the predecessor, the count before one more
   (inv_sub_pred_member reads a place: no earlier entry of the predecessor). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_sub_pred_member(const unsigned char *block, const unsigned int *chunk, unsigned int j, unsigned int predecessor)
{
  const unsigned int *at;
  unsigned int count = *(const unsigned short *)(chunk + 1), k;
  if ( j > count || (j < count && chunk[2 + j] != chunk[2 + count]) )
    return 0;
  for ( at = *(const unsigned int *const *)(block + 96); at && at != chunk; at = (const unsigned int *)at[0] )
    for ( k = 0; k < *(const unsigned short *)(at + 1); ++k )
      if ( at[2 + k] == predecessor )
        return 0;
  if ( at != chunk )
    return 0;
  for ( k = 0; k < j; ++k )
    if ( chunk[2 + k] == predecessor )
      return 0;
  return 1;
}
