/* Inverse of bb_iexp_an (00407b38), from its code: (opt_5e a note) the position's item
   line pushed for diagnostics; a new action (alloc_action) of kind 1 with the expression
   (return_third), its item (new_item) of the block, put before the given action with the
   flags 0x18 (insert_action_before); the position popped.  So the action gives the
   expression, the given one (its next) and the place before (*previous_before).  1 when
   so. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bb_iexp_an(const unsigned char *block, const unsigned int *action, unsigned int *expression, const unsigned int **previous_before)
{
  const unsigned int *item = (const unsigned int *)action[3];
  const void *item_block, *item_action;
  unsigned int position;
  *expression = action[6];
  return ((const unsigned char *)action)[21] == 1 && item && inv_new_item(item, &item_block, &item_action, &position) && (const unsigned char *)item_block == block
         && item_action == action && inv_insert_action_before(block, action, 0x18, previous_before);
}
