/* Inverse of find_loops (00453610), from its code: the loop roots DAT_004bd610 none, the back
   edges of every dominator tree root from the first block (by +0x54) found
   (find_back_edges, in that order); then each block (by word 0) on a loop (+0x88) given that
   loop's level (+0x14) at +0x8c.  So the calls are read off the state after (the roots in
   order: *calls, their number in *count), each block's +0x8c its loop's level (the word
   before any; a block on no loop keeps it), the roots before any; the calls' effects are
   find_back_edges' (its inverse).  1, or 0 when a level is not so, -1 past max. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_find_loops(const unsigned int *first, const unsigned int **calls, int max, int *count)
{
  const unsigned int *block;
  int n = 0;
  for ( block = first; block; block = (const unsigned int *)block[21] )
    if ( n == max )
      return -1;
    else
      calls[n++] = block;
  *count = n;
  for ( block = first; block; block = (const unsigned int *)block[0] )
    if ( block[34] && block[35] != ((const unsigned int *)block[34])[5] )
      return 0;
  return 1;
}
