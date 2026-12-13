/* Resolve a rule's temporary requirements and count the chosen registers. */
#include "compiler_abi.h"
#include "instruction_rules.h"
extern int ccm_choose_temporaries(SdsInstructionRule ***slots, unsigned int excluded_mask, SdsInstructionRule **output, int capacity);
int backend_count_required_temporaries(int selector, unsigned int excluded_mask)
{
  SdsInstructionRule ***temporary_rule_slots;
  SdsInstructionRuleView *choices[9];

  if ( selector == TEMPORARY_NONE || selector == TEMPORARY_DISABLED )
    return 0;
  temporary_rule_slots = temporary_requirements(selector);
  return ccm_choose_temporaries(temporary_rule_slots, excluded_mask, (SdsInstructionRule **)choices, 9);
}
