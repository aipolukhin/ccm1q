/* Inverse of add_data_float (00409fd3), from its code: none when the home frames are off
   (DAT_004be754: the words any); else flag 0x200 of DAT_004be7e0 set, a new action
   (alloc_action) of kind 13 with the space kind (+0x18), the constant's two words (+0x1c,
   +0x20: the words its second argument points at) and the size (+0x24), put before the current
   block's tail (insert_action_before_tail, no flags); the value it.  So a value none is the
   frames off; another the action's words with the flag set (inv_add_data_float: 1 and the four
   words in out[4] (none: 2), 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int home_frames_off_00409fd3 __asm__("DAT_004be754");
extern unsigned int data_flags_00409fd3 __asm__("DAT_004be7e0");
extern const unsigned int *current_block_00409fd3 __asm__("DAT_004bd66c");
int inv_add_data_float(const unsigned int *value, unsigned int *out)
{
  const unsigned int *previous;
  int k;
  if ( !value )
    return home_frames_off_00409fd3 ? 2 : 0;
  if ( home_frames_off_00409fd3 || !(data_flags_00409fd3 & 0x200) || !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 13
       || !inv_insert_action_before_tail(current_block_00409fd3, value, 0, &previous) )
    return 0;
  for ( k = 0; k < 4; ++k )
    out[k] = value[6 + k];
  return 1;
}
