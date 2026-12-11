/* Inverse of pop_stack_mode (004549bf), from its code: the top (mode_stack_top) replaced by
   the cell it links to when there is one (the bottom cell stays); 1.  So the top after is the
   top before's link, or the top before itself when that links to none: a top before is a member
   when it links to the top after, or is the top after and links to none
   (inv_pop_stack_mode_holds: 1, or 0; the value always 1). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_pop_stack_mode_holds(unsigned int top_after, int value, unsigned int top_before)
{
  unsigned int link;
  if ( value != 1 || !inv_decay_operand_readable((const void *)top_before, 4) )
    return 0;
  link = *(const unsigned int *)top_before;
  return link ? link == top_after : top_before == top_after;
}
