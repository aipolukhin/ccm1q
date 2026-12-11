/* Inverse of insert_action_at_head (00408827), from its code: the action before the
   owner's first (+0x10): its next the old first, its previous 0, the old first's previous
   it, the owner's first it, the owner's flags (+4) ORed with the given ones (the value).
   So the owner after gives the first before (the action's next; its previous before any)
   and the flags before with the value's bits any.  1 when the action heads the owner so. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_insert_action_at_head(const unsigned char *owner, const unsigned int *action, unsigned int value)
{
  const unsigned int *next = (const unsigned int *)action[0];
  return *(const unsigned int *const *)(owner + 16) == action && !action[1] && next && (const unsigned int *)next[1] == action
         && (*(const unsigned int *)(owner + 4) & (value & 0xffff)) == (value & 0xffff);
}
