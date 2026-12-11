/* Inverse of insert_action_before (00408c1f), from its code: the action put before the
   given one (its next it, its previous the given one's before, linked both ways; the head
   for none), the owner's flags (+4) ORed with the value.  So the action after gives the
   place: the given one its next, the one before its previous (*previous_before).  1 when
   linked so. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_insert_action_before(const unsigned char *owner, const unsigned int *action, unsigned int value, const unsigned int **previous_before)
{
  const unsigned int *next = (const unsigned int *)action[0], *previous = (const unsigned int *)action[1];
  *previous_before = previous;
  return next && (const unsigned int *)next[1] == action && (previous ? (const unsigned int *)previous[0] == action : *(const unsigned int *const *)(owner + 16) == action)
         && (*(const unsigned int *)(owner + 4) & (value & 0xffff)) == (value & 0xffff);
}
