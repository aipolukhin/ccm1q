/* Inverse of select_table_4b2458 (00480ce7), from its code: the pointer PTR_DAT_004b2458 set to DAT_004b2460's
   address.  So the pointer before is lost (any); the one now is that address
   (inv_select_table_4b2458_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char target_00480ce7 __asm__("DAT_004b2460");
extern unsigned char *pointer_00480ce7 __asm__("PTR_DAT_004b2458");
int inv_select_table_4b2458_holds(void)
{
  return pointer_00480ce7 == &target_00480ce7;
}
