/* Inverse of insert_action_before_tail (0040878c), from its code: DAT_004b70b8 the
   action's kind (+0x15); the action put before the owner's tail (+0x14: its previous the
   tail's, its next the tail, linked both ways; the head for none); the owner's flags
   ORed; the tail's record (+0x0c) word 0 the diagnostic position.  So the action gives the
   place before (its previous: *previous_before) and the globals; 1 when linked so. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int kind_tail_global __asm__("DAT_004b70b8");
extern unsigned int diagnostic_position_tail __asm__("DAT_004bdcac");

int inv_insert_action_before_tail(const unsigned int *owner, const unsigned int *action, unsigned int flags, const unsigned int **previous_before)
{
  const unsigned int *tail = (const unsigned int *)owner[5], *previous = (const unsigned int *)action[1];
  *previous_before = previous;
  return (const unsigned int *)action[0] == tail && (const unsigned int *)tail[1] == action && (previous ? (const unsigned int *)previous[0] == action : (const unsigned int *)owner[4] == action)
         && kind_tail_global == ((const unsigned char *)action)[21] && *(const unsigned int *)tail[3] == diagnostic_position_tail && (owner[1] & (flags & 0xffff)) == (flags & 0xffff);
}
