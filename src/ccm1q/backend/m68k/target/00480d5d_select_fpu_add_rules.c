/* 00480d5d select_fpu_add_rules (READ: add_assign_rules (opcode 52) slots 27-30 = FADD.X, FADD.S #imm, FADD.S, FADD.D. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *add_assign_rules_27 __asm__("PTR_DAT_004b07d4");
extern _UNKNOWN fadd_x_add_assign_rule __asm__("DAT_004b07e8");
extern _UNKNOWN *add_assign_rules_28 __asm__("PTR_DAT_004b07d8");
extern _UNKNOWN fadd_s_immediate_add_assign_rule __asm__("DAT_004b0800");
extern int add_assign_rules_29 __asm__("DAT_004b07dc");
extern _UNKNOWN fadd_s_add_assign_rule __asm__("DAT_004b0818");
extern int add_assign_rules_30 __asm__("DAT_004b07e0");
extern _UNKNOWN fadd_d_add_assign_rule __asm__("DAT_004b0830");
void select_fpu_add_rules() __asm__("FUN_00480d5d");

void select_fpu_add_rules()
{
  add_assign_rules_27 = &fadd_x_add_assign_rule;
  add_assign_rules_28 = &fadd_s_immediate_add_assign_rule;
  add_assign_rules_29 = (int)&fadd_s_add_assign_rule;
  add_assign_rules_30 = (int)&fadd_d_add_assign_rule;
}
