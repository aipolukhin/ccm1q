/* Inverse of select_tables_4b42ec (00481273), from its code: the pointers PTR_DAT_004b42ec and PTR_DAT_004b4304 set to
   DAT_004b4320's and DAT_004b4338's addresses.  So both before are lost (any); now those addresses
   (inv_select_tables_4b42ec_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char first_table_00481273 __asm__("DAT_004b4320");
extern unsigned char second_table_00481273 __asm__("DAT_004b4338");
extern unsigned char *first_pointer_00481273 __asm__("PTR_DAT_004b42ec");
extern unsigned char *second_pointer_00481273 __asm__("PTR_DAT_004b4304");
int inv_select_tables_4b42ec_holds(void)
{
  return first_pointer_00481273 == &first_table_00481273 && second_pointer_00481273 == &second_table_00481273;
}
