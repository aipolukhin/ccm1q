/* Inverse of add_entry_action (00407986), from its code: a new action (alloc_action) of kind
   30 with its item (new_item of the block and it) at +0x0c, put before the block's tail
   (insert_action_before_tail, no flags), the value insert_action_before_tail's (the
   diagnostic position DAT_004bdcac).  So the action is the tail's previous one now: fresh
   (alloc_action's +0x10 0 and flags 4), kind 30, its item the block's and its, linked so (inv_add_entry_action_holds: 1 when it
   is, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int diagnostic_position_entry __asm__("DAT_004bdcac");
int inv_add_entry_action_holds(const unsigned int *block, int value)
{
  const unsigned int *action = (const unsigned int *)((const unsigned int *)block[5])[1], *previous;
  const void *item_block, *item_action;
  unsigned int position;
  /* (alloc_action's words but +0x0c, which the item takes) */
  return action && !action[4] && ((const unsigned char *)action)[20] == 4 && ((const unsigned char *)action)[21] == 30
         && inv_new_item((const unsigned int *)action[3], &item_block, &item_action, &position) == 1 && item_block == block && item_action == action
         && inv_insert_action_before_tail(block, action, 0, &previous) && value == diagnostic_position_entry;
}
