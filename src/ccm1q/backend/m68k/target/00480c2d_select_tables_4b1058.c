/* 00480c2d select_tables_4b1058 (READ: the pointers PTR_DAT_004b1058 and PTR_DAT_004b1064 set to DAT_004b1098 and DAT_004b10b0 (00480b70, target cpu flags)) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b1058 __asm__("PTR_DAT_004b1058");
extern _UNKNOWN ccm1q_ref_004b1098 __asm__("DAT_004b1098");
extern _UNKNOWN *ccm1q_ref_004b1064 __asm__("PTR_DAT_004b1064");
extern _UNKNOWN ccm1q_ref_004b10b0 __asm__("DAT_004b10b0");
void select_tables_4b1058() __asm__("FUN_00480c2d");

void select_tables_4b1058()
{
  ccm1q_ref_004b1058 = &ccm1q_ref_004b1098;
  ccm1q_ref_004b1064 = &ccm1q_ref_004b10b0;
}
