/* 004665d3 select_table_4aa0dc (READ: the pointer DAT_004aa0dc set to the table DAT_004aa148 (004665ae, flag 2 of DAT_004bd3f6)) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004aa0dc __asm__("DAT_004aa0dc");
extern _UNKNOWN ccm1q_ref_004aa148 __asm__("DAT_004aa148");
void select_table_4aa0dc() __asm__("FUN_004665d3");

void select_table_4aa0dc()
{
  ccm1q_ref_004aa0dc = (int)&ccm1q_ref_004aa148;
}
