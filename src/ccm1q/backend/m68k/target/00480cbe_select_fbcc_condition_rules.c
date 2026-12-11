/* 00480cbe select_fbcc_condition_rules (READ: select_cpu_tables_480b70 when target_option_word & 0x80 (the 68060 target: no FScc): fpu_condition_value_rules slots 0-2 = the FBcc branch rules (byte, word, long). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *fpu_condition_value_rules __asm__("PTR_DAT_004b2450");
extern _UNKNOWN fbcc_byte_condition_value_rule __asm__("DAT_004b2408");
extern _UNKNOWN *fpu_condition_value_rules_1 __asm__("PTR_DAT_004b2454");
extern _UNKNOWN fbcc_word_condition_value_rule __asm__("DAT_004b2420");
extern _UNKNOWN *fpu_condition_value_rules_2 __asm__("PTR_DAT_004b2458");
extern _UNKNOWN fbcc_long_condition_value_rule __asm__("DAT_004b2438");
void select_fbcc_condition_rules() __asm__("FUN_00480cbe");

void select_fbcc_condition_rules()
{
  fpu_condition_value_rules = &fbcc_byte_condition_value_rule;
  fpu_condition_value_rules_1 = &fbcc_word_condition_value_rule;
  fpu_condition_value_rules_2 = &fbcc_long_condition_value_rule;
}
