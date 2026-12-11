/* Inverse of switch_rules (00470535), from its code: the address of the switch rule list
   (DAT_004a8fe0), no input.  So a value gives the call when it is that address (1). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char switch_rule_list_inverse[] __asm__("DAT_004a8fe0");

int inv_switch_rules(const void *value)
{
  return value == (const void *)switch_rule_list_inverse;
}

/* the generating direction: the value switch_rules returns, the rule list emit_switch 004784a2 and switch_range
   0047a669 code the selector with (its opcode_aux_06 the register).  O(1) */
const void *inv_switch_rules_rule(void)
{
  return switch_rule_list_inverse;
}
