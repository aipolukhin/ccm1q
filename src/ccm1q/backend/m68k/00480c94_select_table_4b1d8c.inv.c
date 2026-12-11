/* Inverse of select_table_4b1d8c (00480c94), from its code: the pointer PTR_DAT_004b1d8c set to DAT_004b1db8's
   address.  So the pointer before is lost (any); the one now is that address
   (inv_select_table_4b1d8c_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char target_00480c94 __asm__("DAT_004b1db8");
extern unsigned char *pointer_00480c94 __asm__("PTR_DAT_004b1d8c");
int inv_select_table_4b1d8c_holds(void)
{
  return pointer_00480c94 == &target_00480c94;
}
