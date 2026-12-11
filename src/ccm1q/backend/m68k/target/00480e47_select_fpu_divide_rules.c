/* 00480e47 select_fpu_divide_rules (READ: div_assign_rules (opcode 55) slots 6-9 = FDIV.X, FDIV.S #imm, FDIV.S, FDIV.D. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *div_assign_rules_6 __asm__("PTR_DAT_004b1068");
extern _UNKNOWN fdiv_x_div_assign_rule __asm__("DAT_004b10c8");
extern _UNKNOWN *div_assign_rules_7 __asm__("PTR_DAT_004b106c");
extern _UNKNOWN fdiv_s_immediate_div_assign_rule __asm__("DAT_004b10e0");
extern int div_assign_rules_8 __asm__("DAT_004b1070");
extern _UNKNOWN fdiv_s_div_assign_rule __asm__("DAT_004b10f8");
extern int div_assign_rules_9 __asm__("DAT_004b1074");
extern _UNKNOWN fdiv_d_div_assign_rule __asm__("DAT_004b1110");
void select_fpu_divide_rules() __asm__("FUN_00480e47");

void select_fpu_divide_rules()
{
  div_assign_rules_6 = &fdiv_x_div_assign_rule;
  div_assign_rules_7 = &fdiv_s_immediate_div_assign_rule;
  div_assign_rules_8 = (int)&fdiv_s_div_assign_rule;
  div_assign_rules_9 = (int)&fdiv_d_div_assign_rule;
}
