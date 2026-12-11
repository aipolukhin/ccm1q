/* 00470535 switch_rules (READ: the switch rule list DAT_004a8fe0) */
#include "ccm1q_raw.h"
extern _UNKNOWN register_rule_d0_override __asm__("DAT_004a8fe0");
SdsRuleCandidate *__cdecl switch_rules(int selector_class) __asm__("FUN_00470535");

SdsRuleCandidate *__cdecl switch_rules(int selector_class)
{
  (void)selector_class;
  return (SdsRuleCandidate *)&register_rule_d0_override;
}
