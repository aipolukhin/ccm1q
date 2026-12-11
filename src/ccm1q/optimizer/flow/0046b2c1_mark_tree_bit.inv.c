/* Inverse of mark_tree_bit (0046b2c1), from its code: from a block (none: nothing) over
   its children (+0x50, siblings by +0x54) each node's count (+0x58) one more and the bit
   set in its bitmap (+0x5c, bv_set).  So the nodes walked hold the bit (before any) and
   their counts before one less: their number (inv_mark_tree_bit), -1 when one lacks the
   bit. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_mark_tree_bit(const unsigned int *node, unsigned int bit, int depth)
{
  const unsigned int *child;
  int n = 1;
  if ( !node )
    return 0;
  if ( depth > 4096 || inv_bv_test_holds((const unsigned int *)node[23], bit, 1) != 1 )
    return -1;
  for ( child = (const unsigned int *)node[20]; child; child = (const unsigned int *)child[21] )
  {
    int m = inv_mark_tree_bit(child, bit, depth + 1);
    if ( m < 0 )
      return -1;
    n += m;
  }
  return n;
}
