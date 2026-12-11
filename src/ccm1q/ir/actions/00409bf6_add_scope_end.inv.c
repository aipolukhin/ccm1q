/* Inverse of add_scope_end (00409bf6), from its code: a new action (alloc_action) of kind 25 put
   before the current block's (DAT_004bd66c) tail (insert_action_before_tail, no flags),
   the value it.  So the value is a fresh action of kind 25 linked so
   (inv_add_scope_end_holds: 1 when it is, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_00409bf6 __asm__("DAT_004bd66c");
int inv_add_scope_end_holds(const unsigned int *value)
{
  const unsigned int *previous;
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 25
         && inv_insert_action_before_tail(current_block_00409bf6, value, 0, &previous);
}
