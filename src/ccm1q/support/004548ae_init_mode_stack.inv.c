/* Inverse of init_mode_stack (004548ae), from its code: the mode stack top DAT_004b8684 a
   new 8-byte cell (alloc_pool_2b34_8) with no next and the mode 2 under opt_3b
   (DAT_004be67b), else 0; the value it.  So the top before is lost (any); now such a cell,
   the value (inv_init_mode_stack_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *mode_stack_top_init __asm__("DAT_004b8684");
extern char opt_3b_init __asm__("DAT_004be67b");
int inv_init_mode_stack_holds(const unsigned int *value)
{
  return value && value == mode_stack_top_init && !value[0] && value[1] == (opt_3b_init ? 2u : 0u);
}
