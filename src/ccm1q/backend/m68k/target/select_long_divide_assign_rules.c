#include "compiler_abi.h"
extern char *unsigned_long_divide_rule_slot;
extern char ccm1q_ref_long_divide_assign_rules_supplementary_forms;
extern char *signed_long_divide_rule_slot;
extern char ccm1q_ref_long_divide_assign_rules_supplementary_forms_2;
void select_long_divide_assign_rules();

void select_long_divide_assign_rules()
{
  unsigned_long_divide_rule_slot = &ccm1q_ref_long_divide_assign_rules_supplementary_forms;
  signed_long_divide_rule_slot = &ccm1q_ref_long_divide_assign_rules_supplementary_forms_2;
}
