/* Inverse of select_tables_4b1058 (00480c2d), from its code: the pointers PTR_DAT_004b1058 and PTR_DAT_004b1064 set to
   DAT_004b1098's and DAT_004b10b0's addresses.  So both before are lost (any); now those addresses
   (inv_select_tables_4b1058_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char first_table_00480c2d __asm__("DAT_004b1098");
extern unsigned char second_table_00480c2d __asm__("DAT_004b10b0");
extern unsigned char *first_pointer_00480c2d __asm__("PTR_DAT_004b1058");
extern unsigned char *second_pointer_00480c2d __asm__("PTR_DAT_004b1064");
int inv_select_tables_4b1058_holds(void)
{
  return first_pointer_00480c2d == &first_table_00480c2d && second_pointer_00480c2d == &second_table_00480c2d;
}
