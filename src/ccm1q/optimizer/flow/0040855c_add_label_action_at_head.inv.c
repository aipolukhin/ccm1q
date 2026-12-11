/* Inverse of add_label_action_at_head (0040855c), from its code: a new action
   (alloc_action) of kind 5 with the payload (+0x18), put at the owner's head
   (insert_action_at_head, no flags); the value the action.  So the action gives the payload
   and the head before (its next).  1 when the action is such. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_label_action_at_head(const unsigned char *owner, const unsigned int *action, unsigned int *payload)
{
  *payload = action[6];
  return ((const unsigned char *)action)[21] == 5 && !action[3] && !action[4] && ((const unsigned char *)action)[20] == 4 && inv_insert_action_at_head(owner, action, 0);
}
