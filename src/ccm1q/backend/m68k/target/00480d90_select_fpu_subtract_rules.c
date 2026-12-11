/* 00480d90 select_fpu_subtract_rules (READ: sub_assign_rules (opcode 53) slots 27-30 = FSUB.X, FSUB.S #imm, FSUB.S, FSUB.D. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *sub_assign_rules_27 __asm__("PTR_DAT_004b0b6c");
extern _UNKNOWN fsub_x_sub_assign_rule __asm__("DAT_004b0b80");
extern _UNKNOWN *sub_assign_rules_28 __asm__("PTR_DAT_004b0b70");
extern _UNKNOWN fsub_s_immediate_sub_assign_rule __asm__("DAT_004b0b98");
extern int sub_assign_rules_29 __asm__("DAT_004b0b74");
extern _UNKNOWN fsub_s_sub_assign_rule __asm__("DAT_004b0bb0");
extern int sub_assign_rules_30 __asm__("DAT_004b0b78");
extern _UNKNOWN fsub_d_sub_assign_rule __asm__("DAT_004b0bc8");
void select_fpu_subtract_rules() __asm__("FUN_00480d90");

void select_fpu_subtract_rules()
{
  sub_assign_rules_27 = &fsub_x_sub_assign_rule;
  sub_assign_rules_28 = &fsub_s_immediate_sub_assign_rule;
  sub_assign_rules_29 = (int)&fsub_s_sub_assign_rule;
  sub_assign_rules_30 = (int)&fsub_d_sub_assign_rule;
}
