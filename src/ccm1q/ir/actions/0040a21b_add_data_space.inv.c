/* Inverse of add_data_space (0040a21b), from its code: a new action (alloc_action) of kind
   17 with the word given at +0x18, the byte at +0x1c, the words at +0x20 and +0x24 and a copy
   of the text (allocate_action_bytes, strcpy) at +0x28, put before the current block's tail
   (insert_action_before_tail, no flags); the value it.  So the arguments are the action's
   (inv_add_data_space: 1 with the words in out[4] (out[1] the byte) and the copied text in
   *text, 0 not; the +0x1c word's other bytes are alloc_action's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_space __asm__("DAT_004bd66c");
int inv_add_data_space(const unsigned int *value, unsigned int *out, const char **text)
{
  const unsigned int *previous;
  if ( !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 17 || !value[10]
       || !inv_insert_action_before_tail(current_block_space, value, 0, &previous) )
    return 0;
  out[0] = value[6], out[1] = ((const unsigned char *)value)[28], out[2] = value[8], out[3] = value[9], *text = (const char *)value[10];
  return 1;
}
