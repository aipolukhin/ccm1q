/* Inverse of reset_scope_stack (0047b504), from its code: the scope stack top set to its
   base DAT_004b9cc0, the scope number 0, then push_scope_same(0) its value.  So the top
   and number before are lost (any); the trace is the one push of 0 whose top before
   (push_scope_same's inverse) is the base, the number 0 now and the value the push's
   (inv_reset_scope_stack_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char scope_stack_base_reset __asm__("DAT_004b9cc0");
extern short scope_number_reset __asm__("DAT_004b991c");
int inv_reset_scope_stack_member(int value, const InvDriverCall *calls, int count)
{
  unsigned int top_before;
  if ( count != 1 || calls[0].kind != INV_DRIVER_PUSH_SAME || (short)calls[0].a != 0 || calls[0].value != (unsigned int)value || scope_number_reset )
    return 0;
  return inv_push_scope_same(0, (unsigned int)value, &top_before) && top_before == (unsigned int)&scope_stack_base_reset;
}
