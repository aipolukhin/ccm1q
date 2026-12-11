/* Inverse of select_target_tables_4bd3f6 (004665ae), from its code: with bit 2 of
   target_option_word_2 the selections select_tables_4aa190 (004665e8) and select_table_4aa0dc
   (004665d3), the value the second's; else none, the value the word.  So the trace (the
   selections, each logged with its function's address) and the value are a member when the
   word asks for them so (inv_select_target_tables_4bd3f6_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short target_option_word_2_4bd3f6 __asm__("DAT_004bd3f6");
int inv_select_target_tables_4bd3f6_member(short value, const InvDriverCall *calls, int count)
{
  if ( !(target_option_word_2_4bd3f6 & 2) )
    return count == 0 && value == target_option_word_2_4bd3f6;
  return count == 2 && calls[0].kind == INV_DRIVER_SELECT_TABLE && calls[0].a == 0x4665e8 && calls[1].kind == INV_DRIVER_SELECT_TABLE
         && calls[1].a == 0x4665d3 && value == (short)calls[1].value;
}
