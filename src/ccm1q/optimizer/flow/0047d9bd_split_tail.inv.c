/* Inverse of split_tail (0047d9bd), from its code: a new block (new_block) after the
   block, its +0x38 0, its end kind (+0x24) the block's (the block's 1 then), its flags
   (+4) 0x20a more, the block's +0x28, +0x2c, +0x30, +0x34 copied; the block's actions from
   the merge action on its list (the merge's previous 0, the block's old tail its tail), the
   new block's own end action the block's tail (after the merge's previous, or its head);
   the new block next (word 0) after the block; its successors' predecessors the block
   replaced by it (replace_in_successor_preds), the block its predecessor
   (add_predecessor); both blocks' code flags (bbc_hascode).  So the two blocks after give
   the block before (*before: its head, tail, the merge's previous, its next, its end kind;
   the merge then after that previous, the new block's end action not on it), the new
   block's fields so, its successors holding it, the code flags read so (their words
   before any; the successors' entries before by inv_replace_in_successor_preds_member).
   1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int holds_pred(const unsigned int *block, const unsigned int *predecessor)
{
  const unsigned int *chunk;
  unsigned int m;
  for ( chunk = (const unsigned int *)block[24]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( m = 0; m < ((const unsigned short *)chunk)[2]; ++m )
      if ( (const unsigned int *)chunk[2 + m] == predecessor )
        return 1;
  return 0;
}

int inv_split_tail(const unsigned int *block, const unsigned int *merge, const unsigned int *value, InvSplitTail *before)
{
  const unsigned int *branch_end = (const unsigned int *)block[5], *before_merge;
  const unsigned char **calls;
  int n, k;
  if ( !value || (const unsigned int *)block[0] != value || (const unsigned int *)value[4] != merge || merge[1] || !branch_end || branch_end[0] )
    return 0;
  before_merge = (const unsigned int *)branch_end[1];
  if ( before_merge ? (const unsigned int *)before_merge[0] != branch_end : (const unsigned int *)block[4] != branch_end )
    return 0;
  if ( ((const unsigned char *)block)[36] != 1 || value[14] || (value[1] & ~0x10u) != 0x20a || value[2] || value[3] || value[6] || value[7] )
    return 0;
  for ( k = 10; k <= 13; ++k )
    if ( value[k] != block[k] )
      return 0;
  if ( inv_bbc_hascode_holds((const unsigned char *)value, (value[1] & 0x10) != 0) != 1 || inv_bbc_hascode_holds((const unsigned char *)block, (block[1] & 0x10) != 0) != 1 )
    return 0;
  if ( !inv_add_predecessor((const unsigned char *)value, (unsigned int)block) )
    return 0;
  if ( (n = inv_replace_in_successor_preds_calls(value, &calls)) < 0 )
    return 0;
  for ( k = 0; k < n; ++k )
    if ( calls[k] && !holds_pred((const unsigned int *)calls[k], value) )
      return 0;
  before->head = before_merge ? (const unsigned int *)block[4] : merge, before->tail = (const unsigned int *)value[5], before->before_merge = before_merge;
  before->next = (const unsigned int *)value[0], before->marker = ((const unsigned char *)value)[36];
  return 1;
}
