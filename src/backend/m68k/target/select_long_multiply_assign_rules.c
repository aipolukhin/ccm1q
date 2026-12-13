#include "compiler_abi.h"
extern char *long_multiply_assign_rule_slot;
extern char ccm1q_ref_long_multiply_assign_rules_supplementary_forms;
extern char *long_multiply_exchanged_operands_rule_slot;
void select_long_multiply_assign_rules();

void select_long_multiply_assign_rules()
{
  long_multiply_assign_rule_slot = &ccm1q_ref_long_multiply_assign_rules_supplementary_forms;
  long_multiply_exchanged_operands_rule_slot = &ccm1q_ref_long_multiply_assign_rules_supplementary_forms;
}
