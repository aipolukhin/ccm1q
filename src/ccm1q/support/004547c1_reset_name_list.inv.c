/* Inverse of reset_name_list (004547c1), from its code: the named record list DAT_004b8688
   emptied and its flag DAT_004a7b78 set.  So both before are lost (any); now none and 1
   (inv_reset_name_list_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void *name_list_head_reset __asm__("DAT_004b8688");
extern char name_list_kept_reset __asm__("DAT_004a7b78");
int inv_reset_name_list_holds(void)
{
  return !name_list_head_reset && name_list_kept_reset == 1;
}
