/* Inverse of append_index_entry (00449413), from its code: a list of index chunks (head,
   tail) gets the value at its tail's count (+8 + 4 count), the count one more; a chunk is
   added (allocate_index_chunk: count 0) when there is no tail (it the head too) or the
   tail holds 62.  So the list after gives the list before, by ways: the tail's last word
   the value; (1) the same tail, its count one less; for a tail now holding one entry also
   a new one: (2) after its predecessor on the list holding 62 (*predecessor), (4) the
   first (the head the tail: no tail before, the head any).  The ways, 0 when the list does
   not end with the value. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_append_index_entry(const unsigned int *list, unsigned int value, const unsigned char **predecessor)
{
  const unsigned char *tail = (const unsigned char *)list[1], *chunk;
  unsigned int count;
  int ways = 1;
  *predecessor = 0;
  if ( !tail || !(count = *(const unsigned short *)(tail + 4)) || *(const unsigned int *)(tail + 8 + 4 * (count - 1)) != value )
    return 0;
  if ( count > 1 )
    return ways;
  if ( (const unsigned char *)list[0] == tail )
    return ways | 4;
  for ( chunk = (const unsigned char *)list[0]; chunk && *(const unsigned char *const *)chunk != tail; chunk = *(const unsigned char *const *)chunk )
    ;
  if ( chunk && *(const unsigned short *)(chunk + 4) == 62 )
    *predecessor = chunk, ways |= 2;
  return ways;
}
