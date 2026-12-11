/* 0046658f disable_pcrel_value_rules (READ: init_target_description for word calls (far_call_mode, options byte 0x4d, not 2) on a target without flag 2 of target_option_word_2 (68000, 68010): the PC-relative symbol rules (($0)$z,PC) of the two TRANSPARENT (opcode 40) value lists cut off (their slot 3 zeroed). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern _UNKNOWN *transparent_value_rules_3 __asm__("PTR_DAT_004ab3c4");
extern _UNKNOWN *transparent_long_value_rules_3 __asm__("PTR_DAT_004ab3dc");
void disable_pcrel_value_rules() __asm__("FUN_0046658f");

void disable_pcrel_value_rules()
{
  transparent_value_rules_3 = nullptr;
  transparent_long_value_rules_3 = nullptr;
}
