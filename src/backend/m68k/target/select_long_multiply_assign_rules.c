#include "compiler_abi.h"
#include "target_profile.h"

extern char *long_multiply_assign_rule_slot;
extern char long_multiply_assign_rules_supplementary_forms;
extern char *long_multiply_exchanged_operands_rule_slot;
void select_long_multiply_assign_rules(void)
{
  long_multiply_assign_rule_slot = &long_multiply_assign_rules_supplementary_forms;
  long_multiply_exchanged_operands_rule_slot = &long_multiply_assign_rules_supplementary_forms;
}
