/* Inverse of add_label_action (00408411), from its code: a new action (alloc_action) of
   kind 5 with the payload (+0x18) put before the owner's tail (insert_action_before_tail,
   no flags).  So the action gives the payload and the place before (*previous_before); 1
   when it is such. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_label_action(const unsigned int *owner, const unsigned int *action, unsigned int *payload, const unsigned int **previous_before)
{
  *payload = action[6];
  return ((const unsigned char *)action)[21] == 5 && !action[3] && !action[4] && ((const unsigned char *)action)[20] == 4
         && inv_insert_action_before_tail(owner, action, 0, previous_before);
}
