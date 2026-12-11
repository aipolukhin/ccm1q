/* Inverse of add_data_pad (0040a059), from its code: none when the home frames are off (DAT_004be754:
   the words any); else flag 0x200 of DAT_004be7e0 set, a new action (alloc_action) of kind
   14 with the 2 words given from +0x18, put before the current block's tail
   (insert_action_before_tail, no flags); the value it.  So a value none is the frames off;
   another the action's words with the flag set (inv_add_data_pad: 1 and the words in out[2]
   (none: 2), 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int home_frames_off_0040a059 __asm__("DAT_004be754");
extern unsigned int data_flags_0040a059 __asm__("DAT_004be7e0");
extern const unsigned int *current_block_0040a059 __asm__("DAT_004bd66c");
int inv_add_data_pad(const unsigned int *value, unsigned int *out)
{
  const unsigned int *previous;
  int k;
  if ( !value )
    return home_frames_off_0040a059 ? 2 : 0;
  if ( home_frames_off_0040a059 || !(data_flags_0040a059 & 0x200) || !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 14
       || !inv_insert_action_before_tail(current_block_0040a059, value, 0, &previous) )
    return 0;
  for ( k = 0; k < 2; ++k )
    out[k] = value[6 + k];
  return 1;
}
