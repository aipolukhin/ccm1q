/* Inverse of unlink_block_list (00455eb3), from its code: the block taken off the (head,
   tail) list (+0x40 next, +0x44 previous: its neighbours linked to each other); its own
   links kept; the value its previous.  So the block gives the list before: it between its
   previous and its next.  1 when they are linked to each other. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_unlink_block_list(const unsigned int *list, const unsigned int *block)
{
  const unsigned int *next = (const unsigned int *)block[16], *previous = (const unsigned int *)block[17];
  return (previous ? (const unsigned int *)previous[16] == next : (const unsigned int *)list[0] == next)
         && (next ? (const unsigned int *)next[17] == previous : (const unsigned int *)list[1] == previous);
}
