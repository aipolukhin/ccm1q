/* Inverse of emit_folded_exit (004500de), from its code: the label pair (the label, 0), the
   condition code of the expression (condition_code with the pair); with a statement its
   position set (set_statement_position) and its pending label put (emit_pending_label of
   0, its +0x0c, 1); the jump to the label (emit_jump_to_label with the text), and a second
   label the condition made put (put_internal_label_line).  So the trace gives the arguments
   (inv_emit_folded_exit_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_emit_folded_exit_member(const unsigned int *statement, unsigned int expression, unsigned int label, unsigned int text, const InvDriverCall *calls,
                                int count)
{
  int k = 1;
  if ( count < 2 || calls[0].kind != INV_DRIVER_CONDITION_CODE || calls[0].a != expression || calls[0].c != label || calls[0].d )
    return 0;
  if ( statement )
  {
    if ( count < 4 || calls[1].kind != INV_DRIVER_STATEMENT_POSITION || calls[1].a != (unsigned int)statement || calls[2].kind != INV_DRIVER_PENDING_LABEL
         || calls[2].a || calls[2].b != statement[3] || calls[2].c != 1 )
      return 0;
    k = 3;
  }
  if ( k >= count || calls[k].kind != INV_DRIVER_EMIT_JUMP || calls[k].a != calls[0].value || calls[k].b != label || calls[k].c != text )
    return 0;
  ++k;
  if ( !calls[0].out )
    return count == k;
  return count == k + 1 && calls[k].kind == INV_DRIVER_LABEL_LINE && calls[k].a == calls[0].out;
}
