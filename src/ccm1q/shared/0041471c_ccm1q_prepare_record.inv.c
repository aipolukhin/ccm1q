/* Inverse of ccm1q_prepare_record (0041471c), from its code: the current block closed, with
   the label given by close_with_labelled_jump, without one recorded (ccm1q_record_existing);
   then a pair with a target (word 1) has the block jump to it (set_jump_target), one without
   gets a new 8-byte cell (the pool's) {its list (word 0), the block} as its list; the value
   bb_beg's.  So the trace (the close or the record of the block, the jump when a target,
   bb_beg of the block) gives the label (0 none) and the block; the pair's list before is the
   list now with a target, else the cell's next with the cell holding the block
   (inv_ccm1q_prepare_record_member: 1 with the label and the list before, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_ccm1q_prepare_record_member(const unsigned int *pair, unsigned int value, const InvDriverCall *calls, int count, int *label, unsigned int *list_before)
{
  unsigned int block;
  int k = 0;
  if ( count < 2 )
    return 0;
  block = calls[0].a;
  if ( calls[0].kind == INV_DRIVER_CLOSE_LABELLED && calls[0].b )
    *label = (int)calls[0].b;
  else if ( calls[0].kind == INV_DRIVER_RECORD_EXISTING )
    *label = 0;
  else
    return 0;
  ++k;
  if ( pair[1] )
  {
    if ( calls[k].kind != INV_DRIVER_JUMP_TARGET || calls[k].a != block || calls[k].b != pair[1] )
      return 0;
    ++k;
    *list_before = pair[0];
  }
  else
  {
    const unsigned int *cell = (const unsigned int *)pair[0];
    if ( !cell || cell[1] != block )
      return 0;
    *list_before = cell[0];
  }
  return k == count - 1 && calls[k].kind == INV_DRIVER_BB_BEG && calls[k].a == block && calls[k].value == value;
}
