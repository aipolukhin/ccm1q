/* 00466570 disable_pcrel_indirect_rules (READ: init_target_description, with disable_pcrel_value_rules: the PC-relative symbol rule of the two INDIRECT (opcode 19) operand lists cut off (their slot 5 zeroed). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *indirect_operand_rules_5 __asm__("PTR_DAT_004aacdc");
extern _UNKNOWN *indirect_operand_rules_b_5 __asm__("PTR_DAT_004aacfc");
void disable_pcrel_indirect_rules() __asm__("FUN_00466570");

void disable_pcrel_indirect_rules()
{
  indirect_operand_rules_5 = nullptr;
  indirect_operand_rules_b_5 = nullptr;
}
