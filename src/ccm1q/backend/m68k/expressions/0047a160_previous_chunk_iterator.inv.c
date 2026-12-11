/* Inverse of previous_chunk_iterator (0047a160), from its code: the previous iterator's index
   one less, its owner the same; the previous entry of the chunk while the iterator is past the
   chunk's first entry, else the entry made for that index (make_chunk_iterator from the
   owner), the last of the chunk before; the value the previous.  So the iterator given and the
   previous are a member when the previous is that: in the same chunk one entry back, or the
   last entry of a chunk whose next is the iterator's (inv_previous_chunk_iterator_holds: 1
   when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_previous_chunk_iterator_holds(const unsigned int *previous, const unsigned int *iterator, const unsigned int *value)
{
  if ( value != previous || previous[0] != iterator[0] - 1 || previous[3] != iterator[3] )
    return 0;
  if ( iterator[2] )
    return previous[1] == iterator[1] && previous[2] == iterator[2] - 1;
  return previous[1] && ((const unsigned int *)previous[1])[0] == iterator[1] && previous[2] == ((const unsigned int *)previous[1])[1] - 1;
}
