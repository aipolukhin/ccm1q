/* Inverse of parse_pragma_interrupt (00419d10), from its code: "(" expected (expect_pragma_open:
   a code not 0 given back); in C++ inside a class definition (the dialect byte, then
   nominal_record_unflagged true) the message '"pragma interrupt" not allowed inside' (a trap
   stub here); else exchange_unit_flag(1): the next function is an interrupt handler; then the
   close (expect_pragma_close) its value.  So the trace of those calls and the value are a member
   when the code run on them gives them (inv_parse_pragma_interrupt_member: 1, or 0; -1 the
   message's path). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *next_call(int kind)
{
  return trace_at < trace_count && trace[trace_at].kind == kind ? &trace[trace_at++] : 0;
}
int inv_parse_pragma_interrupt_member(int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *t;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(t = next_call(INV_DRIVER_EXPECT_OPEN)) )
    return 0;
  if ( (short)t->value )
    return trace_at == count && (short)value == (short)t->value;
  if ( (t = next_call(INV_DRIVER_NOMINAL_UNFLAGGED)) && t->value )
    return -1;
  if ( !(t = next_call(INV_DRIVER_UNIT_STEP)) || t->a != 0x454799 || t->b != 1 || !(t = next_call(INV_DRIVER_EXPECT_CLOSE)) )
    return 0;
  return trace_at == count && (short)value == (short)t->value;
}
