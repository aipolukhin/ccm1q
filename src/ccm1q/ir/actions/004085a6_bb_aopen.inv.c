/* Inverse of bb_aopen (004085a6), from its code: a text of 1026 characters or more with its
   end is the fatal "bb_aopen" (ccm_template_error); else a new action (alloc_action) of kind
   6 with a copy of the text (allocate_action_bytes of the length plus one, strcpy through a
   1028-byte buffer) at +0x18, put before the current block's tail (insert_action_before_tail,
   no flags); the value it.  So the action's text is the text given, at most 1025 characters
   (inv_bb_aopen: 1 with the copied text in *text, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_aopen __asm__("DAT_004bd66c");
int inv_bb_aopen(const unsigned int *value, const char **text)
{
  const unsigned int *previous;
  if ( !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 6 || !value[6]
       || strlen((const char *)value[6]) + 1 > 1026 || !inv_insert_action_before_tail(current_block_aopen, value, 0, &previous) )
    return 0;
  *text = (const char *)value[6];
  return 1;
}
