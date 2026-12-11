/* Inverse of select_table_4b105c (00480c18), from its code: the pointer PTR_DAT_004b105c set to DAT_004b1080's
   address.  So the pointer before is lost (any); the one now is that address
   (inv_select_table_4b105c_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char target_00480c18 __asm__("DAT_004b1080");
extern unsigned char *pointer_00480c18 __asm__("PTR_DAT_004b105c");
int inv_select_table_4b105c_holds(void)
{
  return pointer_00480c18 == &target_00480c18;
}
