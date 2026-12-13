#include "compiler_abi.h"

extern char *unsigned_long_divide_rule_slot;
extern char long_divide_assign_rules_supplementary_forms;
extern char *signed_long_divide_rule_slot;
extern char long_divide_assign_rules_supplementary_forms_2;
void select_long_divide_assign_rules(void)
{
  unsigned_long_divide_rule_slot = &long_divide_assign_rules_supplementary_forms;
  signed_long_divide_rule_slot = &long_divide_assign_rules_supplementary_forms_2;
}
