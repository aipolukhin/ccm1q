#include "compiler_abi.h"

extern char *bit_field_assignment_first_choice_slot;
extern char bit_field_assignment_rules_supplementary_forms;
extern char *bit_field_assignment_second_choice_slot;
extern char insert_data_register_into_bit_field_rule;
void select_bit_field_assignment_rules(void)
{
  bit_field_assignment_first_choice_slot = &bit_field_assignment_rules_supplementary_forms;
  bit_field_assignment_second_choice_slot = &insert_data_register_into_bit_field_rule;
}
