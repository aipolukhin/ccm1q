/* Inverse of ccm1q_flow_append (00439719), from its code: the link put at the flow list's
   end (DAT_004bdba0 head, DAT_004bdba4 tail; +0x40 previous, +0x44 next), its ordinal
   (+0x48) the counter (DAT_004b81c0) before, one less after.  So the link gives the tail
   before (its previous) and the counter before (its ordinal); 1 when it ends the list so. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *flow_head_append __asm__("DAT_004bdba0");
extern unsigned int *flow_tail_append __asm__("DAT_004bdba4");
extern unsigned int flow_ordinal_append __asm__("DAT_004b81c0");

int inv_ccm1q_flow_append(const unsigned int *link, const unsigned int **tail_before, unsigned int *counter_before)
{
  const unsigned int *previous = (const unsigned int *)link[16];
  *tail_before = previous, *counter_before = link[18];
  return flow_tail_append == link && !link[17] && flow_ordinal_append == link[18] - 1 && (previous ? (const unsigned int *)previous[17] == link : flow_head_append == link);
}
