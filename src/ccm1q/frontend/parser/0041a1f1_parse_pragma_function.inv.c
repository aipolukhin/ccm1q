/* Inverse of parse_pragma_function (0041a1f1), from its code: "(" expected (expect_pragma_open:
   a code not 0 given back); a token (mode 2): an identifier (57) copied (copy_token_text, 256)
   and the next token scanned; the token given back (push_back_token, the same buffer); a name
   copied pushes its mode (push_stack_mode), none pops (pop_stack_mode); a 0 from either the
   message "invalid #pragma argument" (a trap stub: -1); then the close (expect_pragma_close)
   its value.  So the trace of those calls and the value are a member when the code run on them
   gives them (inv_parse_pragma_function_member: 1, or 0; -1 the message's path). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *next_call(int kind)
{
  return trace_at < trace_count && trace[trace_at].kind == kind ? &trace[trace_at++] : 0;
}
int inv_parse_pragma_function_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *copy = 0, *mode;
  unsigned int token;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = next_call(INV_DRIVER_EXPECT_OPEN)) )
    return 0;
  if ( (short)t->value )
    return trace_at == count && (short)value == (short)t->value;
  if ( !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->b != 2 )
    return 0;
  token = t->a;
  if ( (short)t->value == 57 )
  {
    if ( !(copy = next_call(INV_DRIVER_COPY_TOKEN_TEXT)) || copy->a != token || copy->c != 256 || !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->a != token
         || t->b != 2 )
      return 0;
  }
  if ( !(t = next_call(INV_DRIVER_PUSH_BACK_TOKEN)) || t->a != token )
    return 0;
  if ( copy && copy->value )   /* (the name's first byte set) */
  {
    if ( !(mode = next_call(INV_DRIVER_PUSH_FUNCTION_MODE)) || mode->a != copy->b )
      return 0;
  }
  else if ( !(mode = next_call(INV_DRIVER_POP_FUNCTION_MODE)) )
    return 0;
  if ( !mode->value )
    return -1;   /* (invalid #pragma argument) */
  if ( !(t = next_call(INV_DRIVER_EXPECT_CLOSE)) )
    return 0;
  return trace_at == count && (short)value == (short)t->value;
}
