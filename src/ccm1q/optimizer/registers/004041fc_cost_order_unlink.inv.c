/* Inverse of cost_order_unlink (004041fc), from its code: the binding's next (+0) gets its
   backlink (+0x14) and the predecessor (the backlink, or the cost head) its next; the
   binding's own words kept.  So the binding goes back between its backlink and its next:
   1 when they are linked to each other (the next's backlink the binding's, the
   predecessor's next the binding's next), else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *cost_head_unlink __asm__("DAT_004b7094");

int inv_cost_order_unlink(const unsigned int *binding)
{
  const unsigned int *next = (const unsigned int *)binding[0], *previous = (const unsigned int *)binding[5];
  if ( next && next[5] != binding[5] )
    return 0;
  return previous ? previous[0] == binding[0] : cost_head_unlink == next;
}
