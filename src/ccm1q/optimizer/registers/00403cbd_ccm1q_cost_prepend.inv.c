/* Inverse of ccm1q_cost_prepend (00403cbd), from its code: the link's backlink (+0x14) the
   slot, its next the slot's (or the cost head's) old first, that one's backlink the link's
   next cell, the slot (or the head) the link.  So the link at the slot (or head) with that
   backlink comes off: the slot (or head) before its next, the next's backlink before any.
   1 when the state is the call's, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *cost_head_prepend __asm__("DAT_004b7094");

int inv_ccm1q_cost_prepend(const unsigned int *link, unsigned int **slot)
{
  const unsigned int *next = (const unsigned int *)link[0];
  if ( link[5] != (unsigned int)slot || (slot ? *slot : cost_head_prepend) != link )
    return 0;
  return !next || next[5] == (unsigned int)link;
}
