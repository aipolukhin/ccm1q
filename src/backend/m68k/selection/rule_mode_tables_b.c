#include "compiler_abi.h"

extern char *and_assign_rules;
extern char rule_and_assign_forms_choice_1;
extern char rule_byte_and_assign_form;
extern char *clear_word_bits_0_to_7_rule_slot;
extern char rule_and_assign_forms_choice_3;
extern char rule_and_assign_forms_choice_5;
extern char *clear_word_bits_8_to_15_rule_slot;
extern char rule_and_assign_forms_choice_6;
extern char *clear_long_bits_0_to_7_rule_slot;
extern char rule_and_assign_forms_choice_11;
extern char *clear_long_bits_8_to_15_rule_slot;
extern char rule_and_assign_forms_choice_12;
extern char *clear_long_bits_16_to_23_rule_slot;
extern char rule_and_assign_forms_choice_13;
extern char *clear_long_bits_24_to_31_rule_slot;
extern char rule_and_assign_forms_choice_14;
void rule_mode_tables_b(int mode)
{
  if ( mode )
    and_assign_rules = &rule_and_assign_forms_choice_1;
  else
    and_assign_rules = &rule_byte_and_assign_form;
  if ( mode )
    clear_word_bits_0_to_7_rule_slot = &rule_and_assign_forms_choice_3;
  else
    clear_word_bits_0_to_7_rule_slot = &rule_and_assign_forms_choice_5;
  if ( mode )
    clear_word_bits_8_to_15_rule_slot = &rule_and_assign_forms_choice_3;
  else
    clear_word_bits_8_to_15_rule_slot = &rule_and_assign_forms_choice_6;
  if ( mode )
    clear_long_bits_0_to_7_rule_slot = &rule_and_assign_forms_choice_3;
  else
    clear_long_bits_0_to_7_rule_slot = &rule_and_assign_forms_choice_11;
  if ( mode )
    clear_long_bits_8_to_15_rule_slot = &rule_and_assign_forms_choice_3;
  else
    clear_long_bits_8_to_15_rule_slot = &rule_and_assign_forms_choice_12;
  if ( mode )
    clear_long_bits_16_to_23_rule_slot = &rule_and_assign_forms_choice_3;
  else
    clear_long_bits_16_to_23_rule_slot = &rule_and_assign_forms_choice_13;
  if ( mode )
    clear_long_bits_24_to_31_rule_slot = &rule_and_assign_forms_choice_3;
  else
    clear_long_bits_24_to_31_rule_slot = &rule_and_assign_forms_choice_14;
}
