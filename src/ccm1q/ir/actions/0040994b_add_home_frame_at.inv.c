/* Inverse of add_home_frame_at (0040994b), from its code: add_home_reg_at's action with
   subtype 2, the frame offset at +0x1c.  So the action gives the offset and the name
   (inv_add_home_reg_at_action). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_home_frame_at(const unsigned char *owner, const unsigned char *handle, const unsigned char *action, unsigned int *offset, const char **name)
{
  return inv_add_home_reg_at_action(owner, handle, action, 2, offset, name);
}
