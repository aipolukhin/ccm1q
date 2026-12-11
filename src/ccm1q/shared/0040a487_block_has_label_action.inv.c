/* Inverse of block_has_label_action (0040a487), from its code: along the block's actions
   (+0x10, by word 0) one of kind 5 (a label, +0x15).  So the value gives the blocks with
   one (1) or without (0); inv_block_has_label_action_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_block_has_label_action_holds(const unsigned char *block, int value)
{
  const unsigned int *action;
  for ( action = *(const unsigned int *const *)(block + 16); action && ((const unsigned char *)action)[21] != 5; action = (const unsigned int *)action[0] )
    ;
  return (action != 0) == (value != 0);
}
