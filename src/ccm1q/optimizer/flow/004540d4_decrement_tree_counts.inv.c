/* Inverse of decrement_tree_counts (004540d4), from its code: along the siblings (+4) each
   node's count (+0x14) one less, its children (+8) the same.  So each node's count before
   is the after's plus one: the nodes walked the same way (inv_decrement_tree_counts gives
   their number; inv_decrement_tree_counts_before reads one's). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_decrement_tree_counts(const unsigned int *node, int depth)
{
  int n = 0;
  if ( depth > 4096 )
    return -1;
  for ( ; node; node = (const unsigned int *)node[1] )
  {
    int below = inv_decrement_tree_counts((const unsigned int *)node[2], depth + 1);
    if ( below < 0 )
      return -1;
    n += 1 + below;
  }
  return n;
}

unsigned int inv_decrement_tree_counts_before(const unsigned int *node)
{
  return node[5] + 1;
}
