/* Inverse of select_cpu_tables_481220 (00481220), from its code: with the sign bit of the
   target cpu flags (DAT_004bd3fc) select_tables_4b3998 then select_tables_4b42cc; with
   flag 0x40 of the next byte select_tables_4b42ec.  So the trace of those calls (their
   records' a: 1, 2, 3) is a member when it is the flags' (inv_select_cpu_tables_481220_member:
   1, or 0); the calls' effects are their inverses'. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char target_cpu_flags_select[2] __asm__("DAT_004bd3fc");
int inv_select_cpu_tables_481220_member(const InvDriverCall *calls, int count)
{
  int at = 0;
  if ( target_cpu_flags_select[0] < 0 )
  {
    if ( at + 2 > count || calls[at].kind != INV_DRIVER_SELECT_TABLE || calls[at].a != 1 || calls[at + 1].kind != INV_DRIVER_SELECT_TABLE || calls[at + 1].a != 2 )
      return 0;
    at += 2;
  }
  if ( target_cpu_flags_select[1] & 0x40 )
  {
    if ( at >= count || calls[at].kind != INV_DRIVER_SELECT_TABLE || calls[at].a != 3 )
      return 0;
    ++at;
  }
  return at == count;
}
