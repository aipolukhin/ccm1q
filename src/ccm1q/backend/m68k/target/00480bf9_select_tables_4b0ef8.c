/* 00480bf9 select_tables_4b0ef8 (READ: the pointers PTR_DAT_004b0ef8 and PTR_DAT_004b0efc set to DAT_004b0f18 (00480b70, target cpu flags)) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b0ef8 __asm__("PTR_DAT_004b0ef8");
extern _UNKNOWN ccm1q_ref_004b0f18 __asm__("DAT_004b0f18");
extern _UNKNOWN *ccm1q_ref_004b0efc __asm__("PTR_DAT_004b0efc");
void select_tables_4b0ef8() __asm__("FUN_00480bf9");

void select_tables_4b0ef8()
{
  ccm1q_ref_004b0ef8 = &ccm1q_ref_004b0f18;
  ccm1q_ref_004b0efc = &ccm1q_ref_004b0f18;
}
