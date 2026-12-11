/* Inverse of add_nop (00409b70), from its code: a new action (alloc_action) of kind 20 put
   before the current block's (DAT_004bd66c) tail (insert_action_before_tail, no flags),
   the value it.  So the value is a fresh action of kind 20 linked so
   (inv_add_nop_holds: 1 when it is, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_nop __asm__("DAT_004bd66c");
int inv_add_nop_holds(const unsigned int *value)
{
  const unsigned int *previous;
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 20
         && inv_insert_action_before_tail(current_block_nop, value, 0, &previous);
}
