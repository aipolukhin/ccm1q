#include "compiler_abi.h"

extern char *toggle_word_bits_0_to_7_rule_slot;
extern char byte_xor_assign_byte_immediate_to_data_operand_rule;
extern char toggle_word_low_byte_bit_in_memory_rule;
extern char *toggle_word_bits_8_to_15_rule_slot;
extern char toggle_word_high_byte_bit_in_memory_rule;
extern char *toggle_long_bits_0_to_7_rule_slot;
extern char toggle_long_low_byte_bit_in_memory_rule;
extern char *toggle_long_bits_8_to_15_rule_slot;
extern char toggle_long_second_byte_bit_in_memory_rule;
extern char *toggle_long_bits_16_to_23_rule_slot;
extern char toggle_long_third_byte_bit_in_memory_rule;
extern char *toggle_long_bits_24_to_31_rule_slot;
extern char toggle_long_high_byte_bit_in_memory_rule;
void rule_mode_tables_d(int mode)
{
  if ( mode )
    toggle_word_bits_0_to_7_rule_slot = &byte_xor_assign_byte_immediate_to_data_operand_rule;
  else
    toggle_word_bits_0_to_7_rule_slot = &toggle_word_low_byte_bit_in_memory_rule;
  if ( mode )
    toggle_word_bits_8_to_15_rule_slot = &byte_xor_assign_byte_immediate_to_data_operand_rule;
  else
    toggle_word_bits_8_to_15_rule_slot = &toggle_word_high_byte_bit_in_memory_rule;
  if ( mode )
    toggle_long_bits_0_to_7_rule_slot = &byte_xor_assign_byte_immediate_to_data_operand_rule;
  else
    toggle_long_bits_0_to_7_rule_slot = &toggle_long_low_byte_bit_in_memory_rule;
  if ( mode )
    toggle_long_bits_8_to_15_rule_slot = &byte_xor_assign_byte_immediate_to_data_operand_rule;
  else
    toggle_long_bits_8_to_15_rule_slot = &toggle_long_second_byte_bit_in_memory_rule;
  if ( mode )
    toggle_long_bits_16_to_23_rule_slot = &byte_xor_assign_byte_immediate_to_data_operand_rule;
  else
    toggle_long_bits_16_to_23_rule_slot = &toggle_long_third_byte_bit_in_memory_rule;
  if ( mode )
    toggle_long_bits_24_to_31_rule_slot = &byte_xor_assign_byte_immediate_to_data_operand_rule;
  else
    toggle_long_bits_24_to_31_rule_slot = &toggle_long_high_byte_bit_in_memory_rule;
}
