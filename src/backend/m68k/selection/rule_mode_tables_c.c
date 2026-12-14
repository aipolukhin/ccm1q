#include "compiler_abi.h"

extern char *or_assign_rules;
extern char byte_or_assign_byte_operand_to_data_register_rule;
extern char set_byte_bit_in_memory_or_data_register_rule;
extern char *set_word_bits_0_to_7_rule_slot;
extern char byte_or_assign_byte_immediate_to_data_operand_rule;
extern char set_word_low_byte_bit_in_memory_rule;
extern char *set_word_bits_8_to_15_rule_slot;
extern char set_word_high_byte_bit_in_memory_rule;
extern char *set_long_bits_0_to_7_rule_slot;
extern char set_long_low_byte_bit_in_memory_rule;
extern char *set_long_bits_8_to_15_rule_slot;
extern char set_long_second_byte_bit_in_memory_rule;
extern char *set_long_bits_16_to_23_rule_slot;
extern char set_long_third_byte_bit_in_memory_rule;
extern char *set_long_bits_24_to_31_rule_slot;
extern char set_long_high_byte_bit_in_memory_rule;
void rule_mode_tables_c(int mode)
{
  if ( mode )
    or_assign_rules = &byte_or_assign_byte_operand_to_data_register_rule;
  else
    or_assign_rules = &set_byte_bit_in_memory_or_data_register_rule;
  if ( mode )
    set_word_bits_0_to_7_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
  else
    set_word_bits_0_to_7_rule_slot = &set_word_low_byte_bit_in_memory_rule;
  if ( mode )
    set_word_bits_8_to_15_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
  else
    set_word_bits_8_to_15_rule_slot = &set_word_high_byte_bit_in_memory_rule;
  if ( mode )
    set_long_bits_0_to_7_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
  else
    set_long_bits_0_to_7_rule_slot = &set_long_low_byte_bit_in_memory_rule;
  if ( mode )
    set_long_bits_8_to_15_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
  else
    set_long_bits_8_to_15_rule_slot = &set_long_second_byte_bit_in_memory_rule;
  if ( mode )
    set_long_bits_16_to_23_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
  else
    set_long_bits_16_to_23_rule_slot = &set_long_third_byte_bit_in_memory_rule;
  if ( mode )
    set_long_bits_24_to_31_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
  else
    set_long_bits_24_to_31_rule_slot = &set_long_high_byte_bit_in_memory_rule;
}
