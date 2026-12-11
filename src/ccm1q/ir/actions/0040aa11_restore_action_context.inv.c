/* Inverse of restore_action_context (0040aa11), from its code: the saved block must be the
   block (else the internal error); the block's tail (+0x14) the saved tail, whose next (+0)
   is cleared and whose kind (+0x15) becomes last_action_kind; without one the block's head
   (+0x10) cleared and last_action_kind 0; last_listing_line_number the saved one, the value
   it.  So the tail's next, the head (without a tail) and the two globals before are lost
   (any); now they are those (inv_restore_action_context_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int last_action_kind_restore __asm__("DAT_004b70b8");
extern unsigned int last_listing_line_number_restore __asm__("DAT_004b70bc");
int inv_restore_action_context_holds(const unsigned int *block, const unsigned int *saved_context, unsigned int value)
{
  const unsigned int *tail = (const unsigned int *)saved_context[2];
  if ( saved_context[1] != (unsigned int)block || block[5] != saved_context[2] || last_listing_line_number_restore != saved_context[0] || value != saved_context[0] )
    return 0;
  if ( tail )
    return !tail[0] && last_action_kind_restore == ((const unsigned char *)tail)[0x15];
  return !block[4] && !last_action_kind_restore;
}
