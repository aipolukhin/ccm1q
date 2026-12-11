/* Inverse of select_tables_4b0ef8 (00480bf9), from its code: the pointers PTR_DAT_004b0ef8
   and PTR_DAT_004b0efc both set to DAT_004b0f18's address.  So both before are lost (any);
   now that address (inv_select_tables_4b0ef8_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char table_4b0f18_select __asm__("DAT_004b0f18");
extern unsigned char *pointer_4b0ef8_select __asm__("PTR_DAT_004b0ef8");
extern unsigned char *pointer_4b0efc_select __asm__("PTR_DAT_004b0efc");
int inv_select_tables_4b0ef8_holds(void)
{
  return pointer_4b0ef8_select == &table_4b0f18_select && pointer_4b0efc_select == &table_4b0f18_select;
}
