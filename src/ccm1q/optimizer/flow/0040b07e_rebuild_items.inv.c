/* Inverse of rebuild_items (0040b07e), from its code: rebuild_block_items of every block
   (by word 0).  So every block reads that rule (inv_rebuild_block_items; inv_rebuild_items_holds): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_rebuild_items_holds(const unsigned int *block)
{
  for ( ; block; block = (const unsigned int *)block[0] )
    if ( !inv_rebuild_block_items(block) )
      return 0;
  return 1;
}
