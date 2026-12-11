/* Inverse of set_record_event (00452b1a), from its code: an event index equal to the
   statement count (DAT_004bd648) taken as the last (count less one) with flag 0x40000; the
   record's +0x2c the index, the event's (get_act_handle) boundary slot (+0x10): the
   record's +0x0c the slot's +0x10, flag 4 (+8) the slot's +0x14 bit 1 (cleared first);
   the value the record with the flag 0x40000 or bit 1, else the slot.  So the trace (the
   one get_act_handle call), the flags before and the record now are a member when so: the
   flags but 4 and 0x40000 as before, 0x40000 or-ed (inv_set_record_event_member: 1, or 0);
   the +0x0c and +0x2c words before are lost. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int statement_count_event __asm__("DAT_004bd648");
int inv_set_record_event_member(const unsigned int *record, unsigned int index, const unsigned int *value, unsigned int flags_before,
                                const InvDriverCall *calls, int count)
{
  int last = index == statement_count_event;
  const unsigned int *slot;
  unsigned int flags;
  if ( last )
    index = statement_count_event - 1;
  if ( count != 1 || calls[0].kind != INV_DRIVER_ACT_HANDLE || calls[0].a != index || !calls[0].value )
    return 0;
  slot = (const unsigned int *)((const unsigned int *)calls[0].value)[4];
  flags = (flags_before & ~4u) | (((const unsigned char *)slot)[20] & 1 ? 4u : 0) | (last ? 0x40000u : 0);
  return record[11] == index && record[3] == slot[4] && record[2] == flags
         && value == (last || (((const unsigned char *)slot)[20] & 1) ? record : slot);
}
