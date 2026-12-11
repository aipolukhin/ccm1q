/* Inverse of parse_pragma_switch (0041a2d9), from its code: "(" expected (expect_pragma_open:
   a code not 0 given back); an identifier (57) copied (copy_token_text, 256), "," (44), another
   identifier copied, the two applied (apply_switch_pragma); a missing identifier, a missing
   comma or a rejected pair the messages (trap stubs: -1); then the close (expect_pragma_close)
   its value.  So the trace of those calls and the value are a member when the code run on them
   gives them (inv_parse_pragma_switch_member: 1, or 0; -1 the messages' paths). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *next_call(int kind)
{
  return trace_at < trace_count && trace[trace_at].kind == kind ? &trace[trace_at++] : 0;
}
int inv_parse_pragma_switch_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *scope, *setting;
  unsigned int token;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = next_call(INV_DRIVER_EXPECT_OPEN)) )
    return 0;
  if ( (short)t->value )
    return trace_at == count && (short)value == (short)t->value;
  if ( !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->b != 2 )
    return 0;
  token = t->a;
  if ( (short)t->value != 57 )
    return -1;   /* (invalid #pragma argument) */
  if ( !(scope = next_call(INV_DRIVER_COPY_TOKEN_TEXT)) || scope->a != token || scope->c != 256 || !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->a != token
       || t->b != 2 )
    return 0;
  if ( (short)t->value != 44 )
    return -1;   /* (invalid #pragma delimeter) */
  if ( !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->a != token || t->b != 2 )
    return 0;
  if ( (short)t->value != 57 )
    return -1;
  if ( !(setting = next_call(INV_DRIVER_COPY_TOKEN_TEXT)) || setting->a != token || setting->c != 256 || !(t = next_call(INV_DRIVER_APPLY_SWITCH_PRAGMA))
       || t->a != scope->b || t->b != setting->b )
    return 0;
  if ( !t->value )
    return -1;
  if ( !(t = next_call(INV_DRIVER_EXPECT_CLOSE)) )
    return 0;
  return trace_at == count && (short)value == (short)t->value;
}
