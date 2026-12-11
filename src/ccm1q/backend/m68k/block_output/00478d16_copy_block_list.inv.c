/* Inverse of copy_block_list (00478d16), from its code: a list (head, tail) of a new
   128-byte block (allocate_block128) per block of the source's list (+4, chained by word
   0): with the copy flag its bytes, else its word 1 0; its link 0 then the tail's.  So the
   list after gives the arguments: as many blocks as the source's, linked in order (the
   tail the last, 0 for none); by ways: (1) the flag nonzero, each block's bytes 4..127 the
   source's; (2) the flag 0, each block's word 1 0.  The ways, 0 when the list is not one
   made from the source. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_copy_block_list(const unsigned int *list, const unsigned char *source)
{
  const unsigned int *block = (const unsigned int *)list[0], *from = *(const unsigned int *const *)(source + 4), *last = 0;
  int ways = 3;
  for ( ; from; last = block, block = (const unsigned int *)block[0], from = (const unsigned int *)from[0] )
  {
    if ( !block )
      return 0;
    if ( memcmp(block + 1, from + 1, 124) )
      ways &= ~1;
    if ( block[1] )
      ways &= ~2;
  }
  return !block && list[1] == (unsigned int)last ? ways : 0;
}
