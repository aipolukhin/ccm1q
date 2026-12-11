/* Inverse of push_scope_entry (0047b25b), from its code: (at the nesting limit DAT_004b9a68
   the "blocks nested too deep" message) scope_stack_top (DAT_004bcc24) lowered by 4, the
   two halfwords stored there, the value the second.  So the top before is the top now
   plus 4, the halfwords now the arguments and the value the second
   (inv_push_scope_entry: 1 with *top_before, 0 when they cannot be the call's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int scope_stack_top_entry __asm__("DAT_004bcc24");
int inv_push_scope_entry(short first, short second, short value, unsigned int *top_before)
{
  const short *top = (const short *)scope_stack_top_entry;
  if ( top[0] != first || top[1] != second || value != second )
    return 0;
  *top_before = scope_stack_top_entry + 4;
  return 1;
}
