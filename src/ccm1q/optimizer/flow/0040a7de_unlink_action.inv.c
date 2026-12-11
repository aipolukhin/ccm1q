/* Inverse of unlink_action (0040a7de), from its code: the action taken off the owner's
   list (+0x10 head, +0x14 tail; word 0 next, 4 previous: its neighbours linked to each
   other), its own links kept; the value its previous.  So the action gives the list
   before: it between its previous and its next.  1 when they are linked to each other. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_unlink_action(const unsigned char *owner, const unsigned int *action)
{
  const unsigned int *next = (const unsigned int *)action[0], *previous = (const unsigned int *)action[1];
  return (previous ? (const unsigned int *)previous[0] == next : *(const unsigned int *const *)(owner + 16) == next)
         && (next ? (const unsigned int *)next[1] == previous : *(const unsigned int *const *)(owner + 20) == previous);
}
