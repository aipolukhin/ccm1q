/* Inverse of parse_pragma_noreturn (00419ffe), from its code: "(" expected (expect_pragma_open:
   a code not 0 given back); then while a token (mode 2) is an identifier (57) its text copied
   (copy_token_text, 256) and added to the named list (add_name_to_list), and the next token is
   ","; the token that ends the list given back (push_back_token, the same token buffer); then
   the close (expect_pragma_close) its value.  So the trace of those calls and the value are a
   member when the code run on them gives them (inv_parse_pragma_noreturn_member: 1, or 0); the
   names are the copies' (each copy's buffer the name added). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *next_call(int kind)
{
  return trace_at < trace_count && trace[trace_at].kind == kind ? &trace[trace_at++] : 0;
}
int inv_parse_pragma_noreturn_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *copy, *added;
  unsigned int token;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = next_call(INV_DRIVER_EXPECT_OPEN)) )
    return 0;
  if ( (short)t->value )
    return trace_at == count && (short)value == (short)t->value;
  if ( !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->b != 2 )
    return 0;
  token = t->a;
  while ( (short)t->value == 57 )
  {
    if ( !(copy = next_call(INV_DRIVER_COPY_TOKEN_TEXT)) || copy->a != token || copy->c != 256 || !(added = next_call(INV_DRIVER_ADD_LISTED_NAME))
         || added->a != copy->b || !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->a != token || t->b != 2 )
      return 0;
    if ( (short)t->value != 44 )
      break;
    if ( !(t = next_call(INV_DRIVER_SCAN_TOKEN)) || t->a != token || t->b != 2 )
      return 0;
  }
  if ( !(t = next_call(INV_DRIVER_PUSH_BACK_TOKEN)) || t->a != token || !(t = next_call(INV_DRIVER_EXPECT_CLOSE)) )
    return 0;
  return trace_at == count && (short)value == (short)t->value;
}
