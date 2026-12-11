/* Inverse of select_tables_4b42cc (00481292), from its code: the pointers PTR_DAT_004b42cc and PTR_DAT_004b42d0 set to
   DAT_004b4390's and DAT_004b43a8's addresses.  So both before are lost (any); now those addresses
   (inv_select_tables_4b42cc_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char first_table_00481292 __asm__("DAT_004b4390");
extern unsigned char second_table_00481292 __asm__("DAT_004b43a8");
extern unsigned char *first_pointer_00481292 __asm__("PTR_DAT_004b42cc");
extern unsigned char *second_pointer_00481292 __asm__("PTR_DAT_004b42d0");
int inv_select_tables_4b42cc_holds(void)
{
  return first_pointer_00481292 == &first_table_00481292 && second_pointer_00481292 == &second_table_00481292;
}
