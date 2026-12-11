/* 00480be4 select_table_4b023c (READ: the pointer PTR_DAT_004b023c set to DAT_004b0250 (00480b70, target cpu flags)) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b023c __asm__("PTR_DAT_004b023c");
extern _UNKNOWN ccm1q_ref_004b0250 __asm__("DAT_004b0250");
void select_table_4b023c() __asm__("FUN_00480be4");

void select_table_4b023c()
{
  ccm1q_ref_004b023c = &ccm1q_ref_004b0250;
}
