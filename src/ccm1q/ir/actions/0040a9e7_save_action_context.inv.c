/* Inverse of save_action_context (0040a9e7), from its code: the saved context's +4 the block,
   +8 the block's tail action (+0x14), +0 last_listing_line_number; the value that number.
   So the context before is lost (any); now those three, the value the line number
   (inv_save_action_context_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int last_listing_line_number_save __asm__("DAT_004b70bc");
int inv_save_action_context_holds(const unsigned int *block, const unsigned int *saved_context, unsigned int value)
{
  return saved_context[1] == (unsigned int)block && saved_context[2] == block[5] && saved_context[0] == last_listing_line_number_save && value == saved_context[0];
}
