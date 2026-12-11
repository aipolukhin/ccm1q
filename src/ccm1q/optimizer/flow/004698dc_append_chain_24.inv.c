/* Inverse of append_chain_24 (004698dc), from its code: the record put at the end of the
   chain DAT_004b8be0 (linked by +0x18): the last one's link, or the head for none; its own
   link kept.  So the chain after gives the chain before: without the record, its
   predecessor (*predecessor; none: the chain empty).  1 when the record follows the end
   so. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *chain_24_head __asm__("DAT_004b8be0");

int inv_append_chain_24(const unsigned int *record, const unsigned int **predecessor)
{
  const unsigned int *at;
  *predecessor = 0;
  if ( chain_24_head == record )
    return 1;
  for ( at = chain_24_head; at && (const unsigned int *)at[6] != record; at = (const unsigned int *)at[6] )
    ;
  *predecessor = at;
  return at != 0;
}
