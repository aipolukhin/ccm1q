/* Inverse of add_listing_line (004086f9), from its code: when the last action's kind
   (DAT_004b70b8) is 9 a later line (above DAT_004b70bc) goes into the current block's
   (DAT_004bd66c) tail's previous action (+0x18) and DAT_004b70bc, an earlier one changes
   nothing (the value then uninitialised: not read); else a new action (alloc_action) of
   kind 9 with the line put before the tail (insert_action_before_tail), DAT_004b70bc the
   line, the value it.  So with the kind before and the last line before:
   inv_add_listing_line_member, 1 when the state now (and in the second case the value)
   is the rule's, 0 not; the last line before is any below the line when it was taken. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_listing __asm__("DAT_004bd66c");
extern unsigned int last_line_listing __asm__("DAT_004b70bc");
int inv_add_listing_line_member(unsigned int line, const unsigned int *value, int kind_before, unsigned int last_before)
{
  const unsigned int *previous;
  if ( kind_before == 9 )
  {
    if ( line > last_before )
      return last_line_listing == line && ((const unsigned int *)((const unsigned int *)current_block_listing[5])[1])[6] == line;
    return last_line_listing == last_before;
  }
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 9 && value[6] == line
         && inv_insert_action_before_tail(current_block_listing, value, 0, &previous) && last_line_listing == line;
}
