/* Inverse of find_back_edges (004536a4), from its code: over the block's predecessors (+0x60
   chunks) each whose relation mask holds the block's index (block_in_relation: the block
   dominates it) is a back edge: add_natural_loop(block, predecessor); then the same for its
   children (+0x50, siblings by +0x54) recursively.  Nothing else is changed but by
   add_natural_loop, and that changes neither the masks, the predecessors nor those links.
   So the calls are read off the state after: the back edges in the code's order (pairs[]:
   header, predecessor; their number, -1 past max or the depth); each call's own effects
   are add_natural_loop's (its inverse). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int walk(const unsigned int *block, const unsigned int **pairs, int max, int n, int depth)
{
  const unsigned int *chunk, *child;
  int j;
  if ( depth > 4096 )
    return -1;
  for ( chunk = (const unsigned int *)block[24]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < ((const unsigned short *)chunk)[2]; ++j )
    {
      const unsigned int *predecessor = (const unsigned int *)chunk[2 + j];
      if ( inv_block_in_relation_holds(block, predecessor, 1) == 1 )
      {
        if ( n >= max )
          return -1;
        pairs[2 * n] = block, pairs[2 * n + 1] = predecessor, ++n;
      }
    }
  for ( child = (const unsigned int *)block[20]; child; child = (const unsigned int *)child[21] )
    if ( (n = walk(child, pairs, max, n, depth + 1)) < 0 )
      return -1;
  return n;
}

int inv_find_back_edges(const unsigned int *first, const unsigned int **pairs, int max)
{
  return walk(first, pairs, max, 0, 0);
}
