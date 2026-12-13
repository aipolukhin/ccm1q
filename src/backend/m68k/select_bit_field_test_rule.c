#include "compiler_abi.h"
extern char *bit_field_test_value_rule_slot;
extern char ccm1q_ref_bit_field_test_rule_supplementary_forms;
void select_bit_field_test_rule();

void select_bit_field_test_rule()
{
  bit_field_test_value_rule_slot = &ccm1q_ref_bit_field_test_rule_supplementary_forms;
}
