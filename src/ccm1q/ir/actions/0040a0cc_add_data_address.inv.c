/* Inverse of add_data_address (0040a0cc), from its code: none when the home frames are off;
   else flag 0x200 of statement_kinds_seen set, a new action (alloc_action) of kind 15 with
   the three words given at +0x18, +0x1c, +0x20 and a copy of the text (allocate_action_bytes,
   strcpy) at +0x24, put before the current block's tail (insert_action_before_tail, no
   flags); the value it.  So a value none is the frames off; another the action's words and
   text with the flag set (inv_add_data_address: 1 with the words in out[3] and the copied
   text in *text, 2 for none, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int home_frames_off_address __asm__("DAT_004be754");
extern unsigned int statement_kinds_seen_address __asm__("DAT_004be7e0");
extern const unsigned int *current_block_address __asm__("DAT_004bd66c");
int inv_add_data_address(const unsigned int *value, unsigned int *out, const char **text)
{
  const unsigned int *previous;
  if ( !value )
    return home_frames_off_address ? 2 : 0;
  if ( home_frames_off_address || !(statement_kinds_seen_address & 0x200) || !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 15
       || !value[9] || !inv_insert_action_before_tail(current_block_address, value, 0, &previous) )
    return 0;
  out[0] = value[6], out[1] = value[7], out[2] = value[8], *text = (const char *)value[9];
  return 1;
}
