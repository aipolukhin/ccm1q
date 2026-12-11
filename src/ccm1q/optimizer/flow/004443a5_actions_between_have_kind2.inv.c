/* Inverse of actions_between_have_kind2 (004443a5), from its code: from the first
   handle's boundary slot (+0x10, the action it holds) along the actions to the second's
   slot, whether one has kind 2 (+0x15).  So the value is read by the same walk
   (inv_actions_between_have_kind2_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_actions_between_have_kind2_holds(const unsigned char *first, const unsigned char *second, int value)
{
  const unsigned int *action;
  for ( action = **(const unsigned int *const *const *)(first + 16); action != *(const unsigned int *const *)(second + 16); action = (const unsigned int *)action[0] )
    if ( ((const unsigned char *)action)[21] == 2 )
      return value == 1;
  return value == 0;
}
