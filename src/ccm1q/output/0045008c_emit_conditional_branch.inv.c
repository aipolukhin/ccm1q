/* Inverse of emit_conditional_branch (0045008c), from its code: the label pair (the label, 0)
   on the stack, the expression's condition code (condition_code with the pair), the jump to
   the label on it (emit_jump_to_label with the text), and a second label the condition made
   put (put_internal_label_line).  So the trace (the condition's pre-order record with the
   pair at its entry and its second label after, the jump's, the label's) gives the
   arguments (inv_emit_conditional_branch_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_emit_conditional_branch_member(unsigned int expression, unsigned int label, unsigned int text, const InvDriverCall *calls, int count)
{
  if ( count < 2 || calls[0].kind != INV_DRIVER_CONDITION_CODE || calls[0].a != expression || calls[0].c != label || calls[0].d || calls[1].kind != INV_DRIVER_EMIT_JUMP
       || calls[1].a != calls[0].value || calls[1].b != label || calls[1].c != text )
    return 0;
  if ( !calls[0].out )
    return count == 2;
  return count == 3 && calls[2].kind == INV_DRIVER_LABEL_LINE && calls[2].a == calls[0].out;
}
