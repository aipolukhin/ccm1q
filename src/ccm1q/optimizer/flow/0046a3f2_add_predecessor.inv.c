/* Inverse of add_predecessor (0046a3f2), from its code: a block's predecessor chunks
   (+0x60; one made when none: new_pred_chunk) searched for the predecessor; present:
   nothing; else it put after the last entry of the last chunk (a new chunk after it when
   that holds 5).  So the chunks after give, by ways: (1) present before (the chunks as
   they are; the first chunk then made if it holds nothing else); (2) added: the last
   chunk's last entry it, no other entry it, the count before one less (a chunk now holding
   only it new, after a full one or the first).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_predecessor(const unsigned char *block, unsigned int predecessor)
{
  const unsigned int *chunk, *last = 0;
  unsigned int k, count = 0, n;
  int ways = 0, seen = 0;
  if ( !block )
    return 1;
  for ( chunk = *(const unsigned int *const *)(block + 96); chunk; last = chunk, chunk = (const unsigned int *)chunk[0] )
    for ( n = *(const unsigned short *)(chunk + 1), k = 0; k < n; ++k, ++count )
      seen += chunk[2 + k] == predecessor;
  if ( !last )
    return 0;
  if ( seen )
    ways |= 1;
  n = *(const unsigned short *)(last + 1);
  if ( seen == 1 && n && last[2 + n - 1] == predecessor )
    ways |= 2;
  (void)count;
  return ways;
}
