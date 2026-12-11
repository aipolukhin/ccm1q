/* 00480c61 select_tables_4b11c0 (READ: the words PTR_DAT_004b11c0, PTR_DAT_004b11cc, DAT_004b11d0, DAT_004b11d4 set to DAT_004b11f8, 1210, 1228, 1240 (00480b70, target cpu flags)) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b11c0 __asm__("PTR_DAT_004b11c0");
extern _UNKNOWN ccm1q_ref_004b11f8 __asm__("DAT_004b11f8");
extern _UNKNOWN *ccm1q_ref_004b11cc __asm__("PTR_DAT_004b11cc");
extern _UNKNOWN ccm1q_ref_004b1210 __asm__("DAT_004b1210");
extern int ccm1q_ref_004b11d0 __asm__("DAT_004b11d0");
extern _UNKNOWN ccm1q_ref_004b1228 __asm__("DAT_004b1228");
extern int ccm1q_ref_004b11d4 __asm__("DAT_004b11d4");
extern _UNKNOWN ccm1q_ref_004b1240 __asm__("DAT_004b1240");
void select_tables_4b11c0() __asm__("FUN_00480c61");

void select_tables_4b11c0()
{
  ccm1q_ref_004b11c0 = &ccm1q_ref_004b11f8;
  ccm1q_ref_004b11cc = &ccm1q_ref_004b1210;
  ccm1q_ref_004b11d0 = (int)&ccm1q_ref_004b1228;
  ccm1q_ref_004b11d4 = (int)&ccm1q_ref_004b1240;
}
