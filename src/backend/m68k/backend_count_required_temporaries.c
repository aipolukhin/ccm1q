/* Resolve the selector to its temporary rules and count the chosen slots. Selectors 0
 * and 255 require none. */
#include "compiler_abi.h"
extern SdsInstructionRule ***__cdecl tmpneeds(int selector);
extern int __cdecl ccm_choose_temporaries(SdsInstructionRule ***slots, unsigned int excluded_mask, SdsInstructionRule **output, int capacity);
int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask);

int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask)
{
  SdsInstructionRule ***temporary_rule_slots;
  SdsInstructionRuleView *choices[9];

  if ( !selector || selector == 255 )
    return 0;
  temporary_rule_slots = tmpneeds(selector);
  return ccm_choose_temporaries(temporary_rule_slots, excluded_mask, (SdsInstructionRule **)choices, 9);
}
