/* Inverse of next_token (0041a750), from its code: the poll counter is counted up (from 0x32
   on poll_break: the counter 0, the key and hook polled); the replay list is noted as the
   replayed one; a replay list's token (004337f8: a trap stub, -1) is returned from it; else
   the scanner's token (get_token), its line listed (listing_source_line of the scanned
   token's +4), the previous position the token position before and the token position the
   scanned token's +4; recording under 004bdc28 (004339c7: a trap stub, -1).  So the counter,
   the positions before (the wrapper's) and after and the trace (the scan's and the
   listing's records) give the value; the previous position before is overwritten: any
   (inv_next_token_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int poll_break_counter_next __asm__("DAT_004bedc0");
extern unsigned int replayed_token_list_next __asm__("DAT_004b73dc");
extern unsigned int token_replay_list_next __asm__("DAT_004bdc2c");
extern unsigned int previous_token_position_next __asm__("DAT_004b73d8");
extern unsigned int token_position_next __asm__("DAT_004be4d4");
extern const unsigned int *scanned_token_next __asm__("DAT_004a2e1c");
extern unsigned int token_recorder_next __asm__("DAT_004bdc28");
extern unsigned int recording_paused_next __asm__("DAT_004b73d0");
int inv_next_token_member(unsigned int counter_before, unsigned int position_before, char position_saved_before, int value, const InvDriverCall *calls,
                          int count)
{
  if ( poll_break_counter_next != (counter_before + 1 >= 0x32 ? 0 : counter_before + 1) )
    return 0;
  if ( replayed_token_list_next )   /* (the replay list at entry: its path) */
    return -1;
  if ( token_replay_list_next )
    return 0;
  if ( count != 2 || calls[0].kind != INV_DRIVER_GET_TOKEN || (short)calls[0].value != (short)value || calls[1].kind != INV_DRIVER_LISTING_LINE
       || calls[1].a != scanned_token_next[1] )
    return 0;
  if ( token_recorder_next && (!position_saved_before || !recording_paused_next) )
    return -1;
  return previous_token_position_next == position_before && token_position_next == scanned_token_next[1];
}
