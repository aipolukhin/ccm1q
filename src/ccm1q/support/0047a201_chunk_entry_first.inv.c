/* Inverse of chunk_entry_first (0047a201), from its code: the iterator's (index, chunk,
   relative, owner) entry first word, at the chunk's +8 plus 8 per relative entry.  The
   value is that word; the iterators giving it are those whose entry holds it
   (inv_chunk_entry_first_holds: 1 when the iterator's does, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_chunk_entry_first_holds(const unsigned int *iterator, int value)
{
  return *(const int *)(iterator[1] + 8 * iterator[2] + 8) == value;
}
