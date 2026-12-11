/* 00481292 select_tables_4b42cc (READ: the pointers PTR_DAT_004b42cc and PTR_DAT_004b42d0 set to DAT_004b4390 and DAT_004b43a8) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b42cc __asm__("PTR_DAT_004b42cc");
extern _UNKNOWN ccm1q_ref_004b4390 __asm__("DAT_004b4390");
extern _UNKNOWN *ccm1q_ref_004b42d0 __asm__("PTR_DAT_004b42d0");
extern _UNKNOWN ccm1q_ref_004b43a8 __asm__("DAT_004b43a8");
void select_tables_4b42cc() __asm__("FUN_00481292");

void select_tables_4b42cc()
{
  ccm1q_ref_004b42cc = &ccm1q_ref_004b4390;
  ccm1q_ref_004b42d0 = &ccm1q_ref_004b43a8;
}
