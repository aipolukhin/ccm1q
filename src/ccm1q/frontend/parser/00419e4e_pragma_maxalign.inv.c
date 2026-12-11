/* Inverse of pragma_maxalign (00419e4e), from its code: "(" expected (expect_pragma_open: a
   code not 0 given back); a token (mode 2): ")" (14) pushed back (push_back_token, the same
   token) and the default ceiling (set_alignment_ceiling 0); a number (60) of one character 1,
   2 or 4 that ceiling (set_alignment_ceiling); another the message (a trap stub); then the
   close (expect_pragma_close) its value.  So the trace of those calls (the number's text) and
   the value are a member when the code run on them gives them (inv_pragma_maxalign_member:
   1, or 0; -1 the trap stub's path). */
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
int inv_pragma_maxalign_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *c;
  unsigned int first, second;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = next_call(INV_DRIVER_EXPECT_OPEN)) )
    return 0;
  if ( (short)t->value )
    return trace_at == count && (short)value == (short)t->value;
  if ( !(t = scanned()) )
    return 0;
  first = t->c & 0xff, second = (t->c >> 8) & 0xff;
  if ( (short)t->value == 14 )
  {
    if ( !(c = next_call(INV_DRIVER_PUSH_BACK_TOKEN)) || c->a != t->a )
      return 0;
    first = '0';
  }
  else if ( !((short)t->value == 60 && !second && (first == '1' || first == '2' || first == '4')) )
    return -1;
  if ( !(c = next_call(INV_DRIVER_ALIGN_CEILING)) || c->a != first - '0' || !(c = next_call(INV_DRIVER_EXPECT_CLOSE)) )
    return 0;
  return trace_at == count && (short)value == (short)c->value;
}
