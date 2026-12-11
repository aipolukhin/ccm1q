/* Inverse of rpl_pred (0046a77c), from its code: in the block's predecessor chunks the
   first entry of the old predecessor replaced by the new (none: the template error).  So
   the place is an entry holding the new one with no entry of the old before it
   (inv_rpl_pred_member reads one: chunk, position). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_rpl_pred_member(const unsigned char *block, const unsigned int *chunk, unsigned int j, unsigned int old, unsigned int replacement)
{
  const unsigned int *at;
  unsigned int k;
  if ( j >= *(const unsigned short *)(chunk + 1) || chunk[2 + j] != replacement )
    return 0;
  for ( at = *(const unsigned int *const *)(block + 96); at; at = (const unsigned int *)at[0] )
    for ( k = 0; k < *(const unsigned short *)(at + 1); ++k )
    {
      if ( at == chunk && k == j )
        return 1;
      if ( at[2 + k] == old )
        return 0;
    }
  return 0;
}
