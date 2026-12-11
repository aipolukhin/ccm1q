/* Inverse of begin_parameter_scope (00437afd), from its code: a numbered scope pushed
   (push_numbered_scope), an internal scope-start symbol (class 114, no name) made; with a
   class record (C++: its "this" parameter, constructor or destructor: not followed, -1)
   more; an end symbol (class 115) made; the counter advanced (advance_counter, plain:
   not traced); the start symbol's +4 the stack mode (stack_top_mode: 2, else 0) with bit
   31 and both symbols' flags 8 (C++, opt_50: another word, -1); the value the start
   symbol.  So the trace of those calls is a member when it is that rule's and the symbols
   now are so (their flags the creation's none and 8) (inv_begin_parameter_scope_member: 1,
   or 0); each creation's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_parameter_scope __asm__("DAT_004be690");
int inv_begin_parameter_scope_member(const unsigned int *record, const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned int *start, *end;
  unsigned int word;
  if ( record || opt_50_parameter_scope )
    return -1;
  if ( count != 4 || calls[0].kind != INV_DRIVER_PUSH_NUMBERED || calls[1].kind != INV_DRIVER_CREATE_SYMBOL || calls[1].b || calls[1].c != 114 || calls[1].d
       || calls[2].kind != INV_DRIVER_CREATE_SYMBOL || calls[2].b || calls[2].c != 115 || calls[2].d || calls[3].kind != INV_DRIVER_STACK_TOP_MODE )
    return 0;
  start = (const unsigned int *)calls[1].value, end = (const unsigned int *)calls[2].value;
  word = (calls[3].value ? 2u : 0u) | 0x80000000u;
  return value == start && start[1] == word && start[2] == 8 && end[2] == 8;
}
