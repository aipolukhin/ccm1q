/* 00481254 select_tables_4b3998 (READ: the pointers PTR_DAT_004b3998 and PTR_DAT_004b399c set to DAT_004b39d0 and DAT_004b39e8) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b3998 __asm__("PTR_DAT_004b3998");
extern _UNKNOWN ccm1q_ref_004b39d0 __asm__("DAT_004b39d0");
extern _UNKNOWN *ccm1q_ref_004b399c __asm__("PTR_DAT_004b399c");
extern _UNKNOWN ccm1q_ref_004b39e8 __asm__("DAT_004b39e8");
void select_tables_4b3998() __asm__("FUN_00481254");

void select_tables_4b3998()
{
  ccm1q_ref_004b3998 = &ccm1q_ref_004b39d0;
  ccm1q_ref_004b399c = &ccm1q_ref_004b39e8;
}
