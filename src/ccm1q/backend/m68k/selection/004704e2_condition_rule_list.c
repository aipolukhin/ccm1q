/* 004704e2 condition_rule_list (READ: crunch: the condition rule list of a type class (from 13 the second)) */
#include "ccm1q_raw.h"
extern _UNKNOWN *fpu_condition_value_rules __asm__("PTR_DAT_004b2450");
extern _UNKNOWN *ccm1q_ref_004b2398 __asm__("PTR_DAT_004b2398");
SdsRuleCandidate **__cdecl condition_rule_list(int type_class) __asm__("FUN_004704e2");

SdsRuleCandidate **__cdecl condition_rule_list(int type_class)
{
  if ( type_class >= 13 )
    return (SdsRuleCandidate **)&fpu_condition_value_rules;
  else
    return (SdsRuleCandidate **)&ccm1q_ref_004b2398;
}
