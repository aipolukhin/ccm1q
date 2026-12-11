/* 00480eb8 select_fpu_push_rules (READ: push_rules (opcode 33) slots 27-28 = FMOVE.S / FMOVE.D to -(A7). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int push_rules_27 __asm__("DAT_004b2314");
extern _UNKNOWN fmove_s_push_rule __asm__("DAT_004b2320");
extern int push_rules_28 __asm__("DAT_004b2318");
extern _UNKNOWN fmove_d_push_rule __asm__("DAT_004b2338");
void select_fpu_push_rules() __asm__("FUN_00480eb8");

void select_fpu_push_rules()
{
  push_rules_27 = (int)&fmove_s_push_rule;
  push_rules_28 = (int)&fmove_d_push_rule;
}
