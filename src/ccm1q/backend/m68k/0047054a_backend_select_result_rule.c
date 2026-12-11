/* 0047054a. Choose the result rule for the type class and report whether it requires a
 * nonregister path. */
#include "ccm1q_raw.h"
extern _UNKNOWN ccm1q_ref_004a9160 __asm__("DAT_004a9160");
extern char float_rules_flag __asm__("DAT_004ac044");
extern _UNKNOWN register_rule_d0_override __asm__("DAT_004a8fe0");
extern _UNKNOWN *result_rule_override __asm__("PTR_DAT_004a9658");
SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");

SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  if ( type_class == 8 || type_class == 9 )
  {
    if ( float_rules_flag )
      return (SdsRuleCandidate *)&ccm1q_ref_004a9160;
  }
  else if ( type_class != 19 )
  {
    return (SdsRuleCandidate *)&register_rule_d0_override;
  }
  *requires_nonregister_path = 1;
  return (SdsRuleCandidate *)result_rule_override;
}
