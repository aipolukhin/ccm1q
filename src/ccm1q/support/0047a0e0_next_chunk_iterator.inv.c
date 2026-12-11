/* Inverse of next_chunk_iterator (0047a0e0), from its code: the next iterator's index one
   more, its owner the same; the next entry of the chunk while the chunk (its count +4)
   has one, else the first (relative 0) of the next chunk (word 0); the value the next.  So
   the iterator given and the next are a member when the next is that (the given one is
   the caller's, read after; inv_next_chunk_iterator_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_next_chunk_iterator_holds(const unsigned int *next, const unsigned int *iterator, const unsigned int *value)
{
  const unsigned int *chunk = (const unsigned int *)iterator[1];
  unsigned int relative = iterator[2] + 1;
  if ( chunk[1] <= relative )
    chunk = (const unsigned int *)chunk[0], relative = 0;
  return value == next && next[0] == iterator[0] + 1 && next[1] == (unsigned int)chunk && next[2] == relative && next[3] == iterator[3];
}
