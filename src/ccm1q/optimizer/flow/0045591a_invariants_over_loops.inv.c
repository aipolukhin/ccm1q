/* Inverse of invariants_over_loops (0045591a), from its code: the loop tree from a loop
   walked children first (+8), then the loop's invariants (loop_invariants), then its
   siblings (+4).  loop_invariants changes no tree link (+4, +8).  So the calls made are
   read off the state after: the loops in that order (*order, their number; -1 past max or
   the depth); each call's effects loop_invariants' inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int walk(const unsigned int *loop, const unsigned int **order, int max, int n, int depth)
{
  if ( !loop )
    return n;
  if ( depth > 4096 )
    return -1;
  if ( (n = walk((const unsigned int *)loop[2], order, max, n, depth + 1)) < 0 )
    return -1;
  if ( n == max )
    return -1;
  order[n++] = loop;
  return walk((const unsigned int *)loop[1], order, max, n, depth + 1);
}

int inv_invariants_over_loops(const unsigned int *loop, const unsigned int **order, int max)
{
  return walk(loop, order, max, 0, 0);
}
