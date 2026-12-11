/* Inverse of select_tables_4b3998 (00481254), from its code: the pointers PTR_DAT_004b3998 and PTR_DAT_004b399c set to
   DAT_004b39d0's and DAT_004b39e8's addresses.  So both before are lost (any); now those addresses
   (inv_select_tables_4b3998_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char first_table_00481254 __asm__("DAT_004b39d0");
extern unsigned char second_table_00481254 __asm__("DAT_004b39e8");
extern unsigned char *first_pointer_00481254 __asm__("PTR_DAT_004b3998");
extern unsigned char *second_pointer_00481254 __asm__("PTR_DAT_004b399c");
int inv_select_tables_4b3998_holds(void)
{
  return first_pointer_00481254 == &first_table_00481254 && second_pointer_00481254 == &second_table_00481254;
}
