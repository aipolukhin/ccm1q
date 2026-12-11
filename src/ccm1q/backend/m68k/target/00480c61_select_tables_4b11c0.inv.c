/* Inverse of select_tables_4b11c0 (00480c61), from its code: the words PTR_DAT_004b11c0,
   PTR_DAT_004b11cc, DAT_004b11d0, DAT_004b11d4 set to the addresses of DAT_004b11f8,
   DAT_004b1210, DAT_004b1228, DAT_004b1240.  So those before are lost (any); now those
   addresses (inv_select_tables_4b11c0_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char table_4b11f8_select __asm__("DAT_004b11f8");
extern unsigned char table_4b1210_select __asm__("DAT_004b1210");
extern unsigned char table_4b1228_select __asm__("DAT_004b1228");
extern unsigned char table_4b1240_select __asm__("DAT_004b1240");
extern unsigned char *word_4b11c0_select __asm__("PTR_DAT_004b11c0");
extern unsigned char *word_4b11cc_select __asm__("PTR_DAT_004b11cc");
extern unsigned char *word_4b11d0_select __asm__("DAT_004b11d0");
extern unsigned char *word_4b11d4_select __asm__("DAT_004b11d4");
int inv_select_tables_4b11c0_holds(void)
{
  return word_4b11c0_select == &table_4b11f8_select && word_4b11cc_select == &table_4b1210_select && word_4b11d0_select == &table_4b1228_select
         && word_4b11d4_select == &table_4b1240_select;
}
