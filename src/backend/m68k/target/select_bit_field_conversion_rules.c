#include "compiler_abi.h"

extern char *bit_field_conversion_first_choice_slot;
extern char bit_field_conversion_rules_supplementary_forms;
extern char *bit_field_conversion_second_choice_slot;
extern char extract_unsigned_bit_field_to_register_rule;
void select_bit_field_conversion_rules(void)
{
  bit_field_conversion_first_choice_slot = &bit_field_conversion_rules_supplementary_forms;
  bit_field_conversion_second_choice_slot = &extract_unsigned_bit_field_to_register_rule;
}
