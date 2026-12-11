/* Inverse of make_chunk_iterator (0047a241), from its code: along the owner's chunks (+0x2c,
   by word 0, counts at +4) the index less each count until a chunk holds it (none: the
   template error chmake); the iterator the index, that chunk, the rest and the owner; the
   value it.  So the owner and index are the iterator's +0x0c and +0; the iterator a
   member when the walk from them reaches its chunk and rest (inv_make_chunk_iterator: 1
   and them in out[2] when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_chunk_iterator(const unsigned int *iterator, const unsigned int *value, unsigned int *out)
{
  const unsigned int *chunk;
  unsigned int rest;
  if ( value != iterator )
    return 0;
  for ( rest = iterator[0], chunk = *(const unsigned int *const *)(iterator[3] + 44); chunk && chunk[1] <= rest; chunk = (const unsigned int *)chunk[0] )
    rest -= chunk[1];
  if ( !chunk || (unsigned int)chunk != iterator[1] || rest != iterator[2] )
    return 0;
  out[0] = iterator[3], out[1] = iterator[0];
  return 1;
}
