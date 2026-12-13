#include "compiler_abi.h"

extern char *or_assign_rules;
extern char rule_or_assign_forms_choice_2;
extern char rule_or_assign_forms_choice_1;
extern char *set_word_bits_0_to_7_rule_slot;
extern char rule_or_assign_forms_choice_4;
extern char rule_or_assign_forms_choice_6;
extern char *set_word_bits_8_to_15_rule_slot;
extern char rule_or_assign_forms_choice_7;
extern char *set_long_bits_0_to_7_rule_slot;
extern char rule_or_assign_forms_choice_12;
extern char *set_long_bits_8_to_15_rule_slot;
extern char rule_or_assign_forms_choice_13;
extern char *set_long_bits_16_to_23_rule_slot;
extern char rule_or_assign_forms_choice_14;
extern char *set_long_bits_24_to_31_rule_slot;
extern char rule_or_assign_forms_choice_15;
void rule_mode_tables_c(int mode)
{
  if ( mode )
    or_assign_rules = &rule_or_assign_forms_choice_2;
  else
    or_assign_rules = &rule_or_assign_forms_choice_1;
  if ( mode )
    set_word_bits_0_to_7_rule_slot = &rule_or_assign_forms_choice_4;
  else
    set_word_bits_0_to_7_rule_slot = &rule_or_assign_forms_choice_6;
  if ( mode )
    set_word_bits_8_to_15_rule_slot = &rule_or_assign_forms_choice_4;
  else
    set_word_bits_8_to_15_rule_slot = &rule_or_assign_forms_choice_7;
  if ( mode )
    set_long_bits_0_to_7_rule_slot = &rule_or_assign_forms_choice_4;
  else
    set_long_bits_0_to_7_rule_slot = &rule_or_assign_forms_choice_12;
  if ( mode )
    set_long_bits_8_to_15_rule_slot = &rule_or_assign_forms_choice_4;
  else
    set_long_bits_8_to_15_rule_slot = &rule_or_assign_forms_choice_13;
  if ( mode )
    set_long_bits_16_to_23_rule_slot = &rule_or_assign_forms_choice_4;
  else
    set_long_bits_16_to_23_rule_slot = &rule_or_assign_forms_choice_14;
  if ( mode )
    set_long_bits_24_to_31_rule_slot = &rule_or_assign_forms_choice_4;
  else
    set_long_bits_24_to_31_rule_slot = &rule_or_assign_forms_choice_15;
}
