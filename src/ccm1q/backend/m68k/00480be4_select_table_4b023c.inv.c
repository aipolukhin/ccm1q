/* Inverse of select_table_4b023c (00480be4), from its code: the pointer PTR_DAT_004b023c set to DAT_004b0250's
   address.  So the pointer before is lost (any); the one now is that address
   (inv_select_table_4b023c_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char target_00480be4 __asm__("DAT_004b0250");
extern unsigned char *pointer_00480be4 __asm__("PTR_DAT_004b023c");
int inv_select_table_4b023c_holds(void)
{
  return pointer_00480be4 == &target_00480be4;
}
