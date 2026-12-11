/* Inverse of new_data_string_action (00409efc), from its code: a new action (alloc_action)
   of kind 11 with the three words given at +0x18, +0x1c and +0x20 and a 47-byte block
   (allocate_action_bytes) at +0x24, not linked; the value it.  So the words are the
   action's (inv_new_data_string_action: 1 and them in out[3] when the value is such an
   action, 0 not; the block's bytes are the allocator's). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_new_data_string_action(const unsigned int *value, unsigned int *out)
{
  if ( !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 11 || !value[9] )
    return 0;
  out[0] = value[6], out[1] = value[7], out[2] = value[8];
  return 1;
}
