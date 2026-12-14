#include "m68k_selection.h"

extern SdsInstructionRule *and_assign_rules;
extern SdsInstructionRule byte_and_assign_byte_operand_to_data_register_rule;
extern SdsInstructionRule rule_byte_and_assign_form;
extern SdsInstructionRule *clear_word_bits_0_to_7_rule_slot;
extern SdsInstructionRule byte_and_assign_byte_immediate_to_data_operand_rule;
extern SdsInstructionRule clear_word_low_byte_bit_in_memory_rule;
extern SdsInstructionRule *clear_word_bits_8_to_15_rule_slot;
extern SdsInstructionRule clear_word_high_byte_bit_in_memory_rule;
extern SdsInstructionRule *clear_long_bits_0_to_7_rule_slot;
extern SdsInstructionRule clear_long_low_byte_bit_in_memory_rule;
extern SdsInstructionRule *clear_long_bits_8_to_15_rule_slot;
extern SdsInstructionRule clear_long_second_byte_bit_in_memory_rule;
extern SdsInstructionRule *clear_long_bits_16_to_23_rule_slot;
extern SdsInstructionRule clear_long_third_byte_bit_in_memory_rule;
extern SdsInstructionRule *clear_long_bits_24_to_31_rule_slot;
extern SdsInstructionRule clear_long_high_byte_bit_in_memory_rule;

void select_bit_clear_rules(int use_volatile_rules)
{
  if (use_volatile_rules)
  {
    and_assign_rules = &byte_and_assign_byte_operand_to_data_register_rule;
    clear_word_bits_0_to_7_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
    clear_word_bits_8_to_15_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
    clear_long_bits_0_to_7_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
    clear_long_bits_8_to_15_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
    clear_long_bits_16_to_23_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
    clear_long_bits_24_to_31_rule_slot = &byte_and_assign_byte_immediate_to_data_operand_rule;
    return;
  }

  and_assign_rules = &rule_byte_and_assign_form;
  clear_word_bits_0_to_7_rule_slot = &clear_word_low_byte_bit_in_memory_rule;
  clear_word_bits_8_to_15_rule_slot = &clear_word_high_byte_bit_in_memory_rule;
  clear_long_bits_0_to_7_rule_slot = &clear_long_low_byte_bit_in_memory_rule;
  clear_long_bits_8_to_15_rule_slot = &clear_long_second_byte_bit_in_memory_rule;
  clear_long_bits_16_to_23_rule_slot = &clear_long_third_byte_bit_in_memory_rule;
  clear_long_bits_24_to_31_rule_slot = &clear_long_high_byte_bit_in_memory_rule;
}
