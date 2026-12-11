/* 0047050b. Return the rule list for alternate preparation. */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004a9230 __asm__("PTR_DAT_004a9230");
SdsRuleCandidate **__cdecl backend_alternate_preparation_rules() __asm__("FUN_0047050b");

SdsRuleCandidate **__cdecl backend_alternate_preparation_rules()
{
  return (SdsRuleCandidate **)&ccm1q_ref_004a9230;
}
