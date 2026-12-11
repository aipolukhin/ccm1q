/* 004705b7. Select the result rule for a conditional arm. The index case can use a separate
 * scratch rule. */
#include "ccm1q_raw.h"
extern _UNKNOWN ccm1q_ref_004a9160 __asm__("DAT_004a9160");
extern char float_rules_flag __asm__("DAT_004ac044");
extern _UNKNOWN index_scratch_rule __asm__("DAT_004a90a0");
extern _UNKNOWN register_rule_d0_override __asm__("DAT_004a8fe0");
extern _UNKNOWN *result_rule_override __asm__("PTR_DAT_004a9658");
SdsRuleCandidate *__cdecl backend_select_arm_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_004705b7");

SdsRuleCandidate *__cdecl backend_select_arm_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  switch ( type_class )
  {
    case 8:
    case 9:
      if ( float_rules_flag )
        return (SdsRuleCandidate *)&ccm1q_ref_004a9160;
      break;
    case 11:
    case 21:
      return (SdsRuleCandidate *)&index_scratch_rule;
    case 19:
      break;
    default:
      return (SdsRuleCandidate *)&register_rule_d0_override;
  }
  *requires_nonregister_path = 1;
  return (SdsRuleCandidate *)result_rule_override;
}
