/* Inverse of add_param_convert (0040835e), from its code: a new action (alloc_action) of
   kind 21 put before the current block's (DAT_004bd66c) tail (insert_action_before_tail,
   flags 0x18), the value it.  So the value is a fresh action of kind 21 linked so
   (inv_add_param_convert_holds: 1 when it is, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_param_convert __asm__("DAT_004bd66c");
int inv_add_param_convert_holds(const unsigned int *value)
{
  const unsigned int *previous;
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 21
         && inv_insert_action_before_tail(current_block_param_convert, value, 0x18, &previous);
}
