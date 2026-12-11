/* Inverse of append_block_list (00455e5a), from its code: the block at the list's (head,
   tail) end: its next (+0x40) 0, its previous (+0x44) the tail, the tail's next it (or the
   head it for none), the tail it; the value the block.  So the block after gives the list
   before: its tail the block's previous (none: the list empty, the head before any); the
   block's link words before any.  1 when the block is the tail, linked so. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_append_block_list(const unsigned int *list, const unsigned int *block, const unsigned int **tail_before)
{
  const unsigned int *previous = (const unsigned int *)block[17];
  *tail_before = previous;
  if ( (const unsigned int *)list[1] != block || block[16] )
    return 0;
  return previous ? (const unsigned int *)previous[16] == block : (const unsigned int *)list[0] == block;
}
