/* Inverse of bb_aire (0040a5d3), from its code: a block ending in a jump (block_ends_in_jump)
   with a pending label list (+0x2c, by word 0, the labels at +4) puts each at the owner's
   head (add_label_action_at_head) and drops the list (0); the value the block (0 for no
   jump end).  So the owner's head after gives the list before: its first k actions fresh
   labels of kind 5 in the list's reverse order (k from 0 to *most: their payloads, the
   list's labels; the list's own records lost).  The value 0: no jump end, nothing done.
   1 when the state is the value's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bb_aire(const unsigned char *owner, const unsigned char *block, const void *value, int *most)
{
  const unsigned int *action;
  *most = 0;
  if ( !value )
    return !(block[36] == 2 || block[36] == 7);
  if ( value != block || *(const unsigned int *)(block + 44) )
    return 0;
  for ( action = *(const unsigned int *const *)(owner + 16); action && ((const unsigned char *)action)[21] == 5 && !action[3] && !action[4] && ((const unsigned char *)action)[20] == 4;
        action = (const unsigned int *)action[0] )
    ++*most;
  return 1;
}
