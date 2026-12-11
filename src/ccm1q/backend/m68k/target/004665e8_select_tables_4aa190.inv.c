/* Inverse of select_tables_4aa190 (004665e8), from its code: eleven pointers set to their
   tables (004aa190..004aa1ac and 004aa4c0..004aa4c8).  So their values before are lost
   (any): the pointers after hold (inv_select_tables_4aa190_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void *tables_4aa190_select[8] __asm__("PTR_DAT_004aa190");
extern void *tables_4aa4c0_select[3] __asm__("PTR_DAT_004aa4c0");
extern unsigned char table_4aa1b8_select __asm__("DAT_004aa1b8");
extern unsigned char table_4aa1d0_select __asm__("DAT_004aa1d0");
extern unsigned char table_4aa1e8_select __asm__("DAT_004aa1e8");
extern unsigned char table_4aa160_select __asm__("DAT_004aa160");
extern unsigned char table_4aa200_select __asm__("DAT_004aa200");
extern unsigned char table_4aa218_select __asm__("DAT_004aa218");
extern unsigned char table_4aa230_select __asm__("DAT_004aa230");
extern unsigned char table_4aa178_select __asm__("DAT_004aa178");
extern unsigned char table_4aa4a8_select __asm__("DAT_004aa4a8");
extern unsigned char table_4aa478_select __asm__("DAT_004aa478");
extern unsigned char table_4aa490_select __asm__("DAT_004aa490");
int inv_select_tables_4aa190_holds(void)
{
  void *const want[8] = {&table_4aa1b8_select, &table_4aa1d0_select, &table_4aa1e8_select, &table_4aa160_select, &table_4aa200_select, &table_4aa218_select,
                         &table_4aa230_select, &table_4aa178_select};
  void *const want_4c0[3] = {&table_4aa4a8_select, &table_4aa478_select, &table_4aa490_select};
  return !memcmp(tables_4aa190_select, want, sizeof(want)) && !memcmp(tables_4aa4c0_select, want_4c0, sizeof(want_4c0));
}
