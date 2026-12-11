/* Inverse of effects_of (0040b97b), from its code: only_effects with an empty pending list;
   a result gets the list at +0x10, no result gives the list itself.  So a result gives the
   ways (bits): 1 an only_effects result (inv_only_effects_node of it, its pending list
   the lists met, joined by ccm1q_construct_49_50 49: 0 when none); 2 the lists met of a
   pure input (any node: one list, or their comma chain); 4 no result: a pure input
   without lists. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_effects_of_node(const InvNode *result, int depth)
{
  int ways = 0;
  if ( !result )
    return 4;
  {
    InvNode without = *result;   /* (only_effects's result before the list went in) */
    without.unknown_10 = 0;
    if ( inv_only_effects_node(&without, depth) & 7 )
      ways |= 1;
  }
  return ways | 2;
}
