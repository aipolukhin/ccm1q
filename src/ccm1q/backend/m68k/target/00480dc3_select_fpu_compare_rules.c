/* 00480dc3 select_fpu_compare_rules (READ: test_value_rules (opcode 64) slots 14-20 = FTST.X/S/D, FCMP.X, FCMP.S #imm, FCMP.S, FCMP.D. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *test_value_rules_14 __asm__("PTR_DAT_004b0d98");
extern _UNKNOWN ftst_x_test_value_rule __asm__("DAT_004b0db8");
extern _UNKNOWN *test_value_rules_15 __asm__("PTR_DAT_004b0d9c");
extern _UNKNOWN ftst_s_test_value_rule __asm__("DAT_004b0dd0");
extern int test_value_rules_16 __asm__("DAT_004b0da0");
extern _UNKNOWN ftst_d_test_value_rule __asm__("DAT_004b0de8");
extern int test_value_rules_17 __asm__("DAT_004b0da4");
extern _UNKNOWN fcmp_x_test_value_rule __asm__("DAT_004b0e00");
extern int test_value_rules_18 __asm__("DAT_004b0da8");
extern _UNKNOWN fcmp_s_immediate_test_value_rule __asm__("DAT_004b0e18");
extern int test_value_rules_19 __asm__("DAT_004b0dac");
extern _UNKNOWN fcmp_s_test_value_rule __asm__("DAT_004b0e30");
extern int test_value_rules_20 __asm__("DAT_004b0db0");
extern _UNKNOWN fcmp_d_test_value_rule __asm__("DAT_004b0e48");
void select_fpu_compare_rules() __asm__("FUN_00480dc3");

void select_fpu_compare_rules()
{
  test_value_rules_14 = &ftst_x_test_value_rule;
  test_value_rules_15 = &ftst_s_test_value_rule;
  test_value_rules_16 = (int)&ftst_d_test_value_rule;
  test_value_rules_17 = (int)&fcmp_x_test_value_rule;
  test_value_rules_18 = (int)&fcmp_s_immediate_test_value_rule;
  test_value_rules_19 = (int)&fcmp_s_test_value_rule;
  test_value_rules_20 = (int)&fcmp_d_test_value_rule;
}
