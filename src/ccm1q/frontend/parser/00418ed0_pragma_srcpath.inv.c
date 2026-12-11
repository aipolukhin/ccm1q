/* Inverse of pragma_srcpath (00418ed0), from its code: a token (mode 2) that is a string
   literal (58, its text from '"'), copied (copy_string_token) into DAT_004a3640 (1026
   bytes) without overflow, then the line end (55) given; else the message (a trap stub
   here) and the last code.  So the trace of those calls and the value are a member when
   they are those and the value 55 (inv_pragma_srcpath_member: 1, or 0; -1 the message's
   path).  The copy's effect is its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char source_path_srcpath[1026] __asm__("DAT_004a3640");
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
int inv_pragma_srcpath_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *c;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = scanned()) )
    return 0;
  if ( (short)t->value != 58 || (t->c & 0xff) != '"' )
    return -1;
  if ( !(c = next_call(INV_DRIVER_COPY_STRING)) || c->a != t->a || c->b != (unsigned int)source_path_srcpath || c->c != 1026 )
    return 0;
  if ( !c->value )
    return -1;
  if ( !(t = scanned()) )
    return 0;
  if ( (short)t->value != 55 )
    return -1;
  return trace_at == count && (short)value == 55;
}
