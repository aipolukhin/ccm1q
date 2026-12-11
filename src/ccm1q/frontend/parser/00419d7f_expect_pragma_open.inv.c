/* Inverse of expect_pragma_open (00419d7f), from its code: a token scanned (mode 2); "("
   (13) gives 0; another the message (a trap stub here) and its code.  So the trace of the
   one scan and the value are a member when the scan's code is 13 and the value 0
   (inv_expect_pragma_open_member: 1, or 0; -1 the message's path). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *next_call(int kind)
{
  return trace_at < trace_count && trace[trace_at].kind == kind ? &trace[trace_at++] : 0;
}
/* a token scanned in mode 2 (its code; its first text bytes in c: +0x10, +0x11, ...) */
static const InvDriverCall *scanned(void)
{
  const InvDriverCall *t = next_call(INV_DRIVER_SCAN_TOKEN);
  return t && t->b == 2 ? t : 0;
}
int inv_expect_pragma_open_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = scanned()) )
    return 0;
  if ( (short)t->value != 13 )
    return -1;
  return trace_at == count && (short)value == 0;
}
