/* Inverse of init_block_tail (004078ef), from its code: (opt_56: save_action_context and
   restore_action_context first, which leave the block's head and tail to be overwritten
   here) a new action (alloc_action) of kind 23 without links, its item (new_item of the block
   and it) at +0x0c, the block's head (+0x10) and tail (+0x14) it.  So the block gives the
   action (its head); the head and tail before any.  1 when they are such. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_init_block_tail(const unsigned int *block, const unsigned int **action)
{
  const unsigned int *a = (const unsigned int *)block[4], *item;
  const void *item_block, *item_action;
  unsigned int position;
  *action = a;
  if ( !a || (const unsigned int *)block[5] != a || a[0] || a[1] || ((const unsigned char *)a)[21] != 23 || !(item = (const unsigned int *)a[3]) )
    return 0;
  return inv_new_item(item, &item_block, &item_action, &position) && item_block == block && item_action == a;
}
