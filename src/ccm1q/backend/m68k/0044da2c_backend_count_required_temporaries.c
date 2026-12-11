/* 0044da2c. Resolve the selector to its temporary rules and count the chosen slots. Selectors 0
 * and 255 require none. */
#include "ccm1q_raw.h"
extern SdsRuleCandidate ***__cdecl tmpneeds(int selector) __asm__("FUN_00470e45");
extern int __cdecl ccm_choose_temporaries(SdsRuleCandidate ***slots, unsigned int excluded_mask, SdsRuleCandidate **output, int capacity) __asm__("FUN_0042122f");
int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask) __asm__("FUN_0044da2c");

int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask)
{
  SdsRuleCandidate ***temporary_rule_slots; // eax
  SDSRuleCandidate *choices[9]; // [esp+Ch] [ebp-24h] BYREF

  if ( !selector || selector == 255 )
    return 0;
  temporary_rule_slots = tmpneeds(selector);
  return ccm_choose_temporaries(temporary_rule_slots, excluded_mask, (SdsRuleCandidate **)choices, 9);
}
