/* Inverse of select_table_4aa0dc (004665d3), from its code: the pointer DAT_004aa0dc set to DAT_004aa148's
   address.  So the pointer before is lost (any); the one now is that address
   (inv_select_table_4aa0dc_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char target_004665d3 __asm__("DAT_004aa148");
extern unsigned char *pointer_004665d3 __asm__("DAT_004aa0dc");
int inv_select_table_4aa0dc_holds(void)
{
  return pointer_004665d3 == &target_004665d3;
}
