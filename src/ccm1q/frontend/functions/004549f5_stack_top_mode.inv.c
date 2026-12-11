/* Inverse of stack_top_mode (004549f5), from its code: the value the +4 word of the list
   head DAT_004b8684.  So the value is that word: 1 when it is, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *stack_top_mode_head __asm__("DAT_004b8684");
int inv_stack_top_mode_holds(int value)
{
  return (unsigned int)value == stack_top_mode_head[1];
}
