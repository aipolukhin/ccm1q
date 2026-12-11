/* Inverse of select_table_4b11c4 (00480c4c), from its code: the pointer PTR_DAT_004b11c4 set to DAT_004b11e0's
   address.  So the pointer before is lost (any); the one now is that address
   (inv_select_table_4b11c4_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char target_00480c4c __asm__("DAT_004b11e0");
extern unsigned char *pointer_00480c4c __asm__("PTR_DAT_004b11c4");
int inv_select_table_4b11c4_holds(void)
{
  return pointer_00480c4c == &target_00480c4c;
}
