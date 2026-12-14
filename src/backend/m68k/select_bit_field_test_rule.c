#include "compiler_abi.h"
#include "target_profile.h"

extern char *bit_field_test_value_rule_slot;
extern char bit_field_test_rule_supplementary_forms;
void select_bit_field_test_rule(void)
{
  bit_field_test_value_rule_slot = &bit_field_test_rule_supplementary_forms;
}
