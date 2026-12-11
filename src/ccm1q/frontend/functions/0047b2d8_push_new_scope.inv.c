/* Inverse of push_new_scope (0047b2d8), from its code: the scope number DAT_004b991c one
   more, push_scope_entry of it and the second halfword of the entry on top before, the
   value its (low 16 bits).  So the number before is the number now less one, the entry
   now (the number now, the second half of the entry below it) push_scope_entry's
   (inv_push_new_scope: 1 with *top_before and *number_before, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short scope_number_new __asm__("DAT_004b991c");
extern unsigned int scope_stack_top_new __asm__("DAT_004bcc24");
int inv_push_new_scope(unsigned int value, unsigned int *top_before, short *number_before)
{
  const short *below = (const short *)(scope_stack_top_new + 4);
  if ( !inv_push_scope_entry(scope_number_new, below[1], (short)value, top_before) )
    return 0;
  *number_before = (short)(scope_number_new - 1);
  return 1;
}
