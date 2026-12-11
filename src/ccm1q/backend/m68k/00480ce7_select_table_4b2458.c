/* 00480ce7 select_table_4b2458 (READ: the pointer PTR_DAT_004b2458 set to DAT_004b2460 (00480b70, target cpu flags)) */
#include "ccm1q_raw.h"
extern _UNKNOWN *fpu_condition_value_rules_2 __asm__("PTR_DAT_004b2458");
extern _UNKNOWN ccm1q_ref_004b2460 __asm__("DAT_004b2460");
void select_table_4b2458() __asm__("FUN_00480ce7");

void select_table_4b2458()
{
  fpu_condition_value_rules_2 = &ccm1q_ref_004b2460;
}
