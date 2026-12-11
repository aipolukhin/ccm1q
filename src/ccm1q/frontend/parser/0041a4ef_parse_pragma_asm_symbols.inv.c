/* Inverse of parse_pragma_asm_symbols (0041a4ef), from its code: "(" expected
   (expect_pragma_open: a code not 0 given back); a token (mode 2): ")" (14) given back
   (push_back_token, the same token) and the empty text set (set_asm_symbol_delimiters: the
   default); a string (58) decoded (copy_string_token, 256) and set, a text it rejects the
   message (a trap stub: -1); another token the message (-1); then the close
   (expect_pragma_close) its value.  So the trace of those calls and the value are a member when
   the code run on them gives them (inv_parse_pragma_asm_symbols_member: 1, or 0; -1 the
   messages' paths). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char empty_text_asm[] __asm__("DAT_004a2af8");
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *next_call(int kind)
{
  return trace_at < trace_count && trace[trace_at].kind == kind ? &trace[trace_at++] : 0;
}
int inv_parse_pragma_asm_symbols_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t, *c;
  unsigned int text;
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
    text = (unsigned int)empty_text_asm;
  }
  else if ( (short)t->value == 58 )
  {
    if ( !(c = next_call(INV_DRIVER_COPY_STRING)) || c->a != t->a || c->c != 256 )
      return 0;
    text = c->b;
  }
  else
    return -1;   /* (invalid #pragma argument) */
  if ( !(c = next_call(INV_DRIVER_SET_ASM_DELIMITERS)) || c->a != text )
    return 0;
  if ( !c->value && (short)t->value == 58 )
    return -1;
  if ( !(c = next_call(INV_DRIVER_EXPECT_CLOSE)) )
    return 0;
  return trace_at == count && (short)value == (short)c->value;
}
