#include "compiler_abi.h"

extern char *toggle_word_bits_0_to_7_rule_slot;
extern char rule_xor_assign_forms_choice_3;
extern char rule_xor_assign_forms_choice_5;
extern char *toggle_word_bits_8_to_15_rule_slot;
extern char rule_xor_assign_forms_choice_6;
extern char *toggle_long_bits_0_to_7_rule_slot;
extern char rule_xor_assign_forms_choice_10;
extern char *toggle_long_bits_8_to_15_rule_slot;
extern char rule_xor_assign_forms_choice_11;
extern char *toggle_long_bits_16_to_23_rule_slot;
extern char rule_xor_assign_forms_choice_12;
extern char *toggle_long_bits_24_to_31_rule_slot;
extern char rule_xor_assign_forms_choice_13;
void rule_mode_tables_d(int mode)
{
  if ( mode )
    toggle_word_bits_0_to_7_rule_slot = &rule_xor_assign_forms_choice_3;
  else
    toggle_word_bits_0_to_7_rule_slot = &rule_xor_assign_forms_choice_5;
  if ( mode )
    toggle_word_bits_8_to_15_rule_slot = &rule_xor_assign_forms_choice_3;
  else
    toggle_word_bits_8_to_15_rule_slot = &rule_xor_assign_forms_choice_6;
  if ( mode )
    toggle_long_bits_0_to_7_rule_slot = &rule_xor_assign_forms_choice_3;
  else
    toggle_long_bits_0_to_7_rule_slot = &rule_xor_assign_forms_choice_10;
  if ( mode )
    toggle_long_bits_8_to_15_rule_slot = &rule_xor_assign_forms_choice_3;
  else
    toggle_long_bits_8_to_15_rule_slot = &rule_xor_assign_forms_choice_11;
  if ( mode )
    toggle_long_bits_16_to_23_rule_slot = &rule_xor_assign_forms_choice_3;
  else
    toggle_long_bits_16_to_23_rule_slot = &rule_xor_assign_forms_choice_12;
  if ( mode )
    toggle_long_bits_24_to_31_rule_slot = &rule_xor_assign_forms_choice_3;
  else
    toggle_long_bits_24_to_31_rule_slot = &rule_xor_assign_forms_choice_13;
}
