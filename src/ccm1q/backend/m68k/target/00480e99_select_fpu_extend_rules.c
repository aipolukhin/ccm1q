/* 00480e99 select_fpu_extend_rules (READ: extend_in_place_rules (opcode 30) slots 14-15 = the double and float rules with an empty template (no code in a floating register). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int extend_in_place_rules_14 __asm__("DAT_004b1da8");
extern _UNKNOWN fpu_extend_in_place_double_rule __asm__("DAT_004b1dd0");
extern int extend_in_place_rules_15 __asm__("DAT_004b1dac");
extern _UNKNOWN fpu_extend_in_place_float_rule __asm__("DAT_004b1de8");
void select_fpu_extend_rules() __asm__("FUN_00480e99");

void select_fpu_extend_rules()
{
  extend_in_place_rules_14 = (int)&fpu_extend_in_place_double_rule;
  extend_in_place_rules_15 = (int)&fpu_extend_in_place_float_rule;
}
