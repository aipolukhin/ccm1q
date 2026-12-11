/* Inverse of line_directive (0041b7fe), from its code: a token (mode 2) that is a number
   (60) with a value (token_decimal_value, limit 0x0fffffff) not 0; the next the line end
   (55), or a string literal (58 from '"') copied (copy_string_token, 1026 bytes) without
   overflow and then the line end; the line set (set_source_line, its value given); with a
   name the name copied (strcpy) into DAT_004a3238 when DAT_004bdcb5 is set, else
   DAT_004a2e30, DAT_004a2e18 set, the value the copy's.  Another token, a value 0 or an
   overflow the message (a trap stub here).  So the trace of those calls and the value are
   a member when the code run on them gives them and, with a name, the buffer chosen is
   the value, holds a name shorter than the copy's room and the flag is set
   (inv_line_directive_member: 1, or 0; -1 the message's paths).  The name's text is the
   copy's (its inverse's; the copy buffer is the frame's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char file_name_line[1032] __asm__("DAT_004a3238");
extern char other_file_name_line __asm__("DAT_004a2e30");
extern char use_file_name_line __asm__("DAT_004bdcb5");
extern char file_named_line __asm__("DAT_004a2e18");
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
int inv_line_directive_member(unsigned int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *d, *c = 0, *s;
  const char *name;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = scanned()) )
    return 0;
  if ( (short)t->value != 60 )
    return -1;
  if ( !(d = next_call(INV_DRIVER_DECIMAL)) || d->a != t->a || d->b != 0x0fffffffu )
    return 0;
  if ( !d->value )
    return -1;
  if ( !(t = scanned()) )
    return 0;
  if ( (short)t->value != 55 )
  {
    if ( (short)t->value != 58 || (t->c & 0xff) != '"' )
      return -1;
    if ( !(c = next_call(INV_DRIVER_COPY_STRING)) || c->a != t->a || c->c != 1026 )
      return 0;
    if ( !c->value )
      return -1;
    if ( !(t = scanned()) )
      return 0;
    if ( (short)t->value != 55 )
      return -1;
  }
  if ( !(s = next_call(INV_DRIVER_SET_LINE)) || s->a != d->value || trace_at != count )
    return 0;
  if ( !c )
    return value == s->value;
  name = use_file_name_line ? file_name_line : &other_file_name_line;
  return value == (unsigned int)name && file_named_line == 1 && strnlen(name, 1026) < 1026;
}
