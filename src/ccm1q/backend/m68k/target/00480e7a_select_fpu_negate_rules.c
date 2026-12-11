/* 00480e7a select_fpu_negate_rules (READ: neg_in_place_rules (opcode 28) slot 3 = FNEG.X, slot 4 = 0 (the list ends there). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *neg_in_place_rules_3 __asm__("PTR_DAT_004b1b9c");
extern _UNKNOWN fneg_x_neg_in_place_rule __asm__("DAT_004b1bb0");
extern _UNKNOWN *neg_in_place_rules_4 __asm__("PTR_DAT_004b1ba0");
void select_fpu_negate_rules() __asm__("FUN_00480e7a");

void select_fpu_negate_rules()
{
  neg_in_place_rules_3 = &fneg_x_neg_in_place_rule;
  neg_in_place_rules_4 = nullptr;
}
