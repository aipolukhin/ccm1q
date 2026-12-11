/* Inverse of add_listing_suspend (00408673), from its code: a new action (alloc_action) of kind 7 put
   before the current block's (DAT_004bd66c) tail (insert_action_before_tail, no flags),
   the value it.  So the value is a fresh action of kind 7 linked so
   (inv_add_listing_suspend_holds: 1 when it is, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_00408673 __asm__("DAT_004bd66c");
int inv_add_listing_suspend_holds(const unsigned int *value)
{
  const unsigned int *previous;
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 7
         && inv_insert_action_before_tail(current_block_00408673, value, 0, &previous);
}
