/* 00481273 select_tables_4b42ec (READ: the pointers PTR_DAT_004b42ec and PTR_DAT_004b4304 set to DAT_004b4320 and DAT_004b4338) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b42ec __asm__("PTR_DAT_004b42ec");
extern _UNKNOWN ccm1q_ref_004b4320 __asm__("DAT_004b4320");
extern _UNKNOWN *ccm1q_ref_004b4304 __asm__("PTR_DAT_004b4304");
extern _UNKNOWN ccm1q_ref_004b4338 __asm__("DAT_004b4338");
void select_tables_4b42ec() __asm__("FUN_00481273");

void select_tables_4b42ec()
{
  ccm1q_ref_004b42ec = &ccm1q_ref_004b4320;
  ccm1q_ref_004b4304 = &ccm1q_ref_004b4338;
}
