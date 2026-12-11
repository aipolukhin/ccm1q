/* 00480d34 select_fpu_test_rules (READ: test_rules (opcode 34 TEST) slots 6-8 = FTST.S, FTST.D, FTST.X. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *test_rules_6 __asm__("PTR_DAT_004b0240");
extern _UNKNOWN ftst_s_test_rule __asm__("DAT_004b0280");
extern _UNKNOWN *test_rules_7 __asm__("PTR_DAT_004b0244");
extern _UNKNOWN ftst_d_test_rule __asm__("DAT_004b0298");
extern int test_rules_8 __asm__("DAT_004b0248");
extern _UNKNOWN ftst_x_test_rule __asm__("DAT_004b0268");
void select_fpu_test_rules() __asm__("FUN_00480d34");

void select_fpu_test_rules()
{
  test_rules_6 = &ftst_s_test_rule;
  test_rules_7 = &ftst_d_test_rule;
  test_rules_8 = (int)&ftst_x_test_rule;
}
