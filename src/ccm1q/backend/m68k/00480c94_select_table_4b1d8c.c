/* 00480c94 select_table_4b1d8c (READ: the pointer PTR_DAT_004b1d8c set to DAT_004b1db8 (00480b70, target cpu flags)) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b1d8c __asm__("PTR_DAT_004b1d8c");
extern _UNKNOWN ccm1q_ref_004b1db8 __asm__("DAT_004b1db8");
void select_table_4b1d8c() __asm__("FUN_00480c94");

void select_table_4b1d8c()
{
  ccm1q_ref_004b1d8c = &ccm1q_ref_004b1db8;
}
