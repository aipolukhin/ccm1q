/* 004665e8 select_tables_4aa190 (READ: the pointers PTR_DAT_004aa190.. set to the tables DAT_004aa1b8..) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004aa190 __asm__("PTR_DAT_004aa190");
extern _UNKNOWN ccm1q_ref_004aa1b8 __asm__("DAT_004aa1b8");
extern _UNKNOWN *ccm1q_ref_004aa194 __asm__("PTR_DAT_004aa194");
extern _UNKNOWN ccm1q_ref_004aa1d0 __asm__("DAT_004aa1d0");
extern int ccm1q_ref_004aa198 __asm__("DAT_004aa198");
extern _UNKNOWN ccm1q_ref_004aa1e8 __asm__("DAT_004aa1e8");
extern int ccm1q_ref_004aa19c __asm__("DAT_004aa19c");
extern _UNKNOWN ccm1q_ref_004aa160 __asm__("DAT_004aa160");
extern int ccm1q_ref_004aa1a0 __asm__("DAT_004aa1a0");
extern _UNKNOWN ccm1q_ref_004aa200 __asm__("DAT_004aa200");
extern int ccm1q_ref_004aa1a4 __asm__("DAT_004aa1a4");
extern _UNKNOWN ccm1q_ref_004aa218 __asm__("DAT_004aa218");
extern int ccm1q_ref_004aa1a8 __asm__("DAT_004aa1a8");
extern _UNKNOWN ccm1q_ref_004aa230 __asm__("DAT_004aa230");
extern int ccm1q_ref_004aa1ac __asm__("DAT_004aa1ac");
extern _UNKNOWN ccm1q_ref_004aa178 __asm__("DAT_004aa178");
extern _UNKNOWN *ccm1q_ref_004aa4c0 __asm__("PTR_DAT_004aa4c0");
extern _UNKNOWN ccm1q_ref_004aa4a8 __asm__("DAT_004aa4a8");
extern _UNKNOWN *ccm1q_ref_004aa4c4 __asm__("PTR_DAT_004aa4c4");
extern _UNKNOWN ccm1q_ref_004aa478 __asm__("DAT_004aa478");
extern int ccm1q_ref_004aa4c8 __asm__("DAT_004aa4c8");
extern _UNKNOWN ccm1q_ref_004aa490 __asm__("DAT_004aa490");
void select_tables_4aa190() __asm__("FUN_004665e8");

void select_tables_4aa190()
{
  ccm1q_ref_004aa190 = &ccm1q_ref_004aa1b8;
  ccm1q_ref_004aa194 = &ccm1q_ref_004aa1d0;
  ccm1q_ref_004aa198 = (int)&ccm1q_ref_004aa1e8;
  ccm1q_ref_004aa19c = (int)&ccm1q_ref_004aa160;
  ccm1q_ref_004aa1a0 = (int)&ccm1q_ref_004aa200;
  ccm1q_ref_004aa1a4 = (int)&ccm1q_ref_004aa218;
  ccm1q_ref_004aa1a8 = (int)&ccm1q_ref_004aa230;
  ccm1q_ref_004aa1ac = (int)&ccm1q_ref_004aa178;
  ccm1q_ref_004aa4c0 = &ccm1q_ref_004aa4a8;
  ccm1q_ref_004aa4c4 = &ccm1q_ref_004aa478;
  ccm1q_ref_004aa4c8 = (int)&ccm1q_ref_004aa490;
}
