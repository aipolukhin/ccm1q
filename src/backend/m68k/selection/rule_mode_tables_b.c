#include "compiler_abi.h"

extern char *and_assign_rules;
extern char byte_and_assign_byte_operand_to_data_register_rule;
extern char rule_byte_and_assign_form;
extern char *clear_word_bits_0_to_7_rule_slot;
extern char byte_and_assign_byte_immediate_to_data_operand_rule;
extern char clear_word_low_byte_bit_in_memory_rule;
extern char *clear_word_bits_8_to_15_rule_slot;
extern char clear_word_high_byte_bit_in_memory_rule;
extern char *clear_long_bits_0_to_7_rule_slot;
extern char clear_long_low_byte_bit_in_memory_rule;
extern char *clear_long_bits_8_to_15_rule_slot;
extern char clear_long_second_byte_bit_in_memory_rule;
extern char *clear_long_bits_16_to_23_rule_slot;
extern char clear_long_third_byte_bit_in_memory_rule;
extern char *clear_long_bits_24_to_31_rule_slot;
extern char clear_long_high_byte_bit_in_memory_rule;
void rule_mode_tables_b(int mode)
{
  if ( mode )
    and_assign_rules = &byte_and_assign_byte_operand_to_data_register_rule;
  else
    and_assign_rules = &rule_byte_and_assign_form;
  if ( mode )
    clear_word_bits_0_to_7_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
  else
    clear_word_bits_0_to_7_rule_slot = &clear_word_low_byte_bit_in_memory_rule;
  if ( mode )
    clear_word_bits_8_to_15_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
  else
    clear_word_bits_8_to_15_rule_slot = &clear_word_high_byte_bit_in_memory_rule;
  if ( mode )
    clear_long_bits_0_to_7_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
  else
    clear_long_bits_0_to_7_rule_slot = &clear_long_low_byte_bit_in_memory_rule;
  if ( mode )
    clear_long_bits_8_to_15_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
  else
    clear_long_bits_8_to_15_rule_slot = &clear_long_second_byte_bit_in_memory_rule;
  if ( mode )
    clear_long_bits_16_to_23_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
  else
    clear_long_bits_16_to_23_rule_slot = &clear_long_third_byte_bit_in_memory_rule;
  if ( mode )
    clear_long_bits_24_to_31_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
  else
    clear_long_bits_24_to_31_rule_slot = &clear_long_high_byte_bit_in_memory_rule;
}
