/* 00480e14 select_fpu_multiply_rules (READ: mul_assign_rules (opcode 54) slots 4-7 = FMUL.X, FMUL.S #imm, FMUL.S, FMUL.D. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *mul_assign_rules_4 __asm__("PTR_DAT_004b0f00");
extern _UNKNOWN fmul_x_mul_assign_rule __asm__("DAT_004b0f30");
extern _UNKNOWN *mul_assign_rules_5 __asm__("PTR_DAT_004b0f04");
extern _UNKNOWN fmul_s_immediate_mul_assign_rule __asm__("DAT_004b0f48");
extern int mul_assign_rules_6 __asm__("DAT_004b0f08");
extern _UNKNOWN fmul_s_mul_assign_rule __asm__("DAT_004b0f60");
extern int mul_assign_rules_7 __asm__("DAT_004b0f0c");
extern _UNKNOWN fmul_d_mul_assign_rule __asm__("DAT_004b0f78");
void select_fpu_multiply_rules() __asm__("FUN_00480e14");

void select_fpu_multiply_rules()
{
  mul_assign_rules_4 = &fmul_x_mul_assign_rule;
  mul_assign_rules_5 = &fmul_s_immediate_mul_assign_rule;
  mul_assign_rules_6 = (int)&fmul_s_mul_assign_rule;
  mul_assign_rules_7 = (int)&fmul_d_mul_assign_rule;
}
