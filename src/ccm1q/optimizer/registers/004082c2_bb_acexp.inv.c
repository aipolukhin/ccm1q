/* Inverse of bb_acexp (004082c2), from its code: no expression, the value 0; else the
   event's action handle (get_act_handle; none the template error), a new action
   (alloc_action) of kind 2 with the expression (+0x18) and the sequence (+0x20), put in
   place (ins_action2) with the owner flags 0x18 of the handle's owner (+0x0c).  So the
   action gives the expression and the sequence; the events: those whose handle's walk
   puts the action there (inv_bb_acexp_holds reads one: the family by membership).  1, or 0
   when the action is not one. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *action_handles_acexp __asm__("DAT_004b8608");
extern unsigned int statement_count_acexp __asm__("DAT_004bd648");

/* the event's handle (get_handle's chunk walk), 0 for none */
const unsigned char *inv_bb_acexp_event_handle(unsigned int event_index)
{
  const unsigned char *chunk = action_handles_acexp;
  if ( event_index >= statement_count_acexp )
    return 0;
  while ( chunk && *(const unsigned short *)(chunk + 4) <= event_index )
    event_index -= *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk;
  return chunk ? ((const unsigned char *const *)(chunk + 8))[event_index] : 0;
}

int inv_bb_acexp(const unsigned char *action, const void **expression, unsigned int *sequence)
{
  *expression = *(const void *const *)(action + 0x18), *sequence = *(const unsigned int *)(action + 0x20);
  return action[0x15] == 2 && *expression && !*(const unsigned int *)(action + 0x0c) && !*(const unsigned int *)(action + 0x10) && action[0x14] == 4;
}

int inv_bb_acexp_holds(const unsigned char *action, unsigned int event_index)
{
  const unsigned char *handle = inv_bb_acexp_event_handle(event_index);
  return handle && inv_ins_action2(*(const unsigned char *const *)(handle + 0x0c), handle, action, 0x18);
}
