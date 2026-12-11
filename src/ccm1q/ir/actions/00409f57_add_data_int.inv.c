/* Inverse of add_data_int (00409f57), from its code: none when the home frames are off (DAT_004be754:
   the words any); else flag 0x200 of DAT_004be7e0 set, a new action (alloc_action) of kind
   12 with the 3 words given from +0x18, put before the current block's tail
   (insert_action_before_tail, no flags); the value it.  So a value none is the frames off;
   another the action's words with the flag set (inv_add_data_int: 1 and the words in out[3]
   (none: 2), 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int home_frames_off_00409f57 __asm__("DAT_004be754");
extern unsigned int data_flags_00409f57 __asm__("DAT_004be7e0");
extern const unsigned int *current_block_00409f57 __asm__("DAT_004bd66c");
int inv_add_data_int(const unsigned int *value, unsigned int *out)
{
  const unsigned int *previous;
  int k;
  if ( !value )
    return home_frames_off_00409f57 ? 2 : 0;
  if ( home_frames_off_00409f57 || !(data_flags_00409f57 & 0x200) || !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 12
       || !inv_insert_action_before_tail(current_block_00409f57, value, 0, &previous) )
    return 0;
  for ( k = 0; k < 3; ++k )
    out[k] = value[6 + k];
  return 1;
}
