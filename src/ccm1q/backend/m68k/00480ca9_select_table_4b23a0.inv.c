/* Inverse of select_table_4b23a0 (00480ca9), from its code: the pointer PTR_DAT_004b23a0 set to DAT_004b23a8's
   address.  So the pointer before is lost (any); the one now is that address
   (inv_select_table_4b23a0_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char target_00480ca9 __asm__("DAT_004b23a8");
extern unsigned char *pointer_00480ca9 __asm__("PTR_DAT_004b23a0");
int inv_select_table_4b23a0_holds(void)
{
  return pointer_00480ca9 == &target_00480ca9;
}
