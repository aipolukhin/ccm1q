/* Inverse of parse_pragma_stack_cleanup (0041a437), from its code: "(" expected
   (expect_pragma_open: a code not 0 given back); a token (mode 2): ")" (14) given back
   (push_back_token, the same token) and the limit 0, a number (60) its decimal value
   (token_decimal_value, up to 0x7fffffff) the limit (set_stack_pop_drop_limit), another the
   message (a trap stub: -1); then the close (expect_pragma_close) its value.  So the trace of
   those calls and the value are a member when the code run on them gives them
   (inv_parse_pragma_stack_cleanup_member: 1, or 0; -1 the message's path). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *next_call(int kind)
{
  return trace_at < trace_count && trace[trace_at].kind == kind ? &trace[trace_at++] : 0;
}
int inv_parse_pragma_stack_cleanup_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *c;
  unsigned int limit;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = next_call(INV_DRIVER_EXPECT_OPEN)) )
    return 0;
  if ( (short)t->value )
    return trace_at == count && (short)value == (short)t->value;
  if ( !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->b != 2 )
    return 0;
  if ( (short)t->value == 14 )
  {
    if ( !(c = next_call(INV_DRIVER_PUSH_BACK_TOKEN)) || c->a != t->a )
      return 0;
    limit = 0;
  }
  else if ( (short)t->value == 60 )
  {
    if ( !(c = next_call(INV_DRIVER_DECIMAL)) || c->a != t->a || c->b != 0x7fffffffu )
      return 0;
    limit = c->value;
  }
  else
    return -1;   /* (invalid #pragma argument) */
  if ( !(c = next_call(INV_DRIVER_SET_DROP_LIMIT)) || c->a != limit || !(c = next_call(INV_DRIVER_EXPECT_CLOSE)) )
    return 0;
  return trace_at == count && (short)value == (short)c->value;
}
