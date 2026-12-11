/* Inverse of push_stack_mode (00454902), from its code: the name's mode (function_mode_code);
   -1: 0 and the stack as it was; else an 8-byte cell (alloc_pool_2b34_8) holding the old top
   and the mode becomes the top (mode_stack_top), 1.  So the value and the top after give the top
   before and the mode (inv_push_stack_mode: 1, or 0 when the value is neither or the top before
   given is not the cell's link; the name is then among function_mode_code's family of the mode,
   -1 for 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_push_stack_mode(int value, unsigned int top_after, unsigned int top_before_given, InvModePush *before)
{
  if ( !value )
  {
    before->top = top_after, before->mode = -1;
    return top_before_given == top_after;
  }
  if ( value != 1 || !inv_decay_operand_readable((const void *)top_after, 8) )
    return 0;
  before->top = ((const unsigned int *)top_after)[0], before->mode = (int)((const unsigned int *)top_after)[1];
  return before->top == top_before_given && (before->mode == 0 || before->mode == 2);
}
