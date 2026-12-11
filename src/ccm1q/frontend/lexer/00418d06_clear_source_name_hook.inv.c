/* Inverse of clear_source_name_hook (00418d06), from its code: the hook DAT_004b58e0 set to
   none.  So the hook before is lost (any); the one now is none
   (inv_clear_source_name_hook_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void *source_name_hook_clear __asm__("DAT_004b58e0");
int inv_clear_source_name_hook_holds(void)
{
  return source_name_hook_clear == 0;
}
