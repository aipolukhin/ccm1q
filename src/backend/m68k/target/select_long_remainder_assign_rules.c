#include "compiler_abi.h"

extern char *unsigned_long_remainder_rule_slot;
extern char long_remainder_assign_rules_supplementary_forms;
extern char *signed_long_remainder_rule_slot;
extern char long_remainder_assign_rules_supplementary_forms_2;
extern int unsigned_long_remainder_stack_rule_slot;
extern char unsigned_long_remainder_stack_rule;
extern int signed_long_remainder_stack_rule_slot;
extern char signed_long_remainder_stack_rule;
void select_long_remainder_assign_rules(void)
{
  unsigned_long_remainder_rule_slot = &long_remainder_assign_rules_supplementary_forms;
  signed_long_remainder_rule_slot = &long_remainder_assign_rules_supplementary_forms_2;
  unsigned_long_remainder_stack_rule_slot = (int)&unsigned_long_remainder_stack_rule;
  signed_long_remainder_stack_rule_slot = (int)&signed_long_remainder_stack_rule;
}
