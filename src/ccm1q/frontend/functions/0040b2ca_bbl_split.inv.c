/* Inverse of bbl_split (0040b2ca), from its code: (under opt_5b a dump: not followed, -1) a
   new block after the given one (bbl_beg), its flags 10; the given block's actions from the
   item on moved to it: the new block's own first action becomes the given block's tail
   (linked after the item's previous, or as the head), the item the new head, the old tail
   the new tail; the new block takes the branch kind (+0x24) and the words +0x28..+0x34, the
   given block's kind 1; both blocks' items rebuilt (rebuild_block_items) and code flags set
   (bbc_hascode, flag 0x10); the value the new block.  So the block before (head, tail, the
   item's previous, kind, words) and the trace (bbl_beg with its value, then the rebuilds
   and code flags of both) are a member when the state now is that move
   (inv_bbl_split_member: 1, or 0); the calls' effects are their inverses'. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_5b_split __asm__("DAT_004be69b");
int inv_bbl_split_member(const unsigned int *block, const unsigned int *item, const unsigned int *value, const InvSplitBefore *before, const InvDriverCall *calls, int count)
{
  const unsigned int *moved = (const unsigned int *)block[5];
  int k;
  if ( opt_5b_split )
    return -1;
  if ( count != 5 || calls[0].kind != INV_DRIVER_BBL_BEG || calls[0].a != (unsigned int)block || calls[0].value != (unsigned int)value
       || calls[1].kind != INV_DRIVER_REBUILD_ITEMS || calls[1].a != (unsigned int)block || calls[2].kind != INV_DRIVER_REBUILD_ITEMS || calls[2].a != (unsigned int)value
       || calls[3].kind != INV_DRIVER_HASCODE || calls[3].a != (unsigned int)block || calls[4].kind != INV_DRIVER_HASCODE || calls[4].a != (unsigned int)value )
    return 0;
  if ( !moved || moved == before->tail || (const unsigned int *)moved[1] != before->previous || item[1] )
    return 0;
  if ( before->previous ? before->previous[0] != (unsigned int)moved || (const unsigned int *)block[4] != before->head : (const unsigned int *)block[4] != moved )
    return 0;
  for ( k = 0; k < 4; ++k )
    if ( value[10 + k] != before->words[k] || block[10 + k] != before->words[k] )
      return 0;
  return (const unsigned int *)value[4] == item && (const unsigned int *)value[5] == before->tail && ((const unsigned char *)value)[36] == before->kind
         && ((const unsigned char *)block)[36] == 1 && (value[1] & ~0x10u) == 10;
}
