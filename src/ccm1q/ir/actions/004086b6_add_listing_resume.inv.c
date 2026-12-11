/* Inverse of add_listing_resume (004086b6), from its code: a new action (alloc_action) of kind 8 put
   before the current block's (DAT_004bd66c) tail (insert_action_before_tail, no flags),
   the value it.  So the value is a fresh action of kind 8 linked so
   (inv_add_listing_resume_holds: 1 when it is, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_004086b6 __asm__("DAT_004bd66c");
int inv_add_listing_resume_holds(const unsigned int *value)
{
  const unsigned int *previous;
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 8
         && inv_insert_action_before_tail(current_block_004086b6, value, 0, &previous);
}
