#include "m68k_selection.h"

extern SdsInstructionRule *or_assign_rules;
extern SdsInstructionRule byte_or_assign_byte_operand_to_data_register_rule;
extern SdsInstructionRule set_byte_bit_in_memory_or_data_register_rule;
extern SdsInstructionRule *set_word_bits_0_to_7_rule_slot;
extern SdsInstructionRule byte_or_assign_byte_immediate_to_data_operand_rule;
extern SdsInstructionRule set_word_low_byte_bit_in_memory_rule;
extern SdsInstructionRule *set_word_bits_8_to_15_rule_slot;
extern SdsInstructionRule set_word_high_byte_bit_in_memory_rule;
extern SdsInstructionRule *set_long_bits_0_to_7_rule_slot;
extern SdsInstructionRule set_long_low_byte_bit_in_memory_rule;
extern SdsInstructionRule *set_long_bits_8_to_15_rule_slot;
extern SdsInstructionRule set_long_second_byte_bit_in_memory_rule;
extern SdsInstructionRule *set_long_bits_16_to_23_rule_slot;
extern SdsInstructionRule set_long_third_byte_bit_in_memory_rule;
extern SdsInstructionRule *set_long_bits_24_to_31_rule_slot;
extern SdsInstructionRule set_long_high_byte_bit_in_memory_rule;

void select_bit_set_rules(int use_volatile_rules)
{
  if (use_volatile_rules)
  {
    or_assign_rules = &byte_or_assign_byte_operand_to_data_register_rule;
    set_word_bits_0_to_7_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
    set_word_bits_8_to_15_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
    set_long_bits_0_to_7_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
    set_long_bits_8_to_15_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
    set_long_bits_16_to_23_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
    set_long_bits_24_to_31_rule_slot = &byte_or_assign_byte_immediate_to_data_operand_rule;
    return;
  }

  or_assign_rules = &set_byte_bit_in_memory_or_data_register_rule;
  set_word_bits_0_to_7_rule_slot = &set_word_low_byte_bit_in_memory_rule;
  set_word_bits_8_to_15_rule_slot = &set_word_high_byte_bit_in_memory_rule;
  set_long_bits_0_to_7_rule_slot = &set_long_low_byte_bit_in_memory_rule;
  set_long_bits_8_to_15_rule_slot = &set_long_second_byte_bit_in_memory_rule;
  set_long_bits_16_to_23_rule_slot = &set_long_third_byte_bit_in_memory_rule;
  set_long_bits_24_to_31_rule_slot = &set_long_high_byte_bit_in_memory_rule;
}
