/* Inverse of bb_iexp (0040817c), from its code: (opt_5e: a note on stdout) a new action
   (alloc_action) of kind 1 with the expression (+0x18, return_third), its item (new_item of
   the block and the action) at +0x0c, put before the block's tail with the flags 0x18
   (insert_action_before_tail).  So the action gives the expression and the place before
   (*previous_before); 1 when it is such. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bb_iexp(const unsigned int *block, const unsigned int *action, unsigned int *expression, const unsigned int **previous_before)
{
  const unsigned int *item = (const unsigned int *)action[3];
  const void *item_block, *item_action;
  unsigned int position;
  *expression = action[6];
  return ((const unsigned char *)action)[21] == 1 && item && inv_new_item(item, &item_block, &item_action, &position) && item_block == block && item_action == action
         && !action[4] && inv_insert_action_before_tail(block, action, 0x18, previous_before);
}
