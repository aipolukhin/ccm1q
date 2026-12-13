#include "compiler_abi.h"
extern char *toggle_word_bits_0_to_7_rule_slot;
extern char xor_assign_byte_rule;
extern char toggle_word_bits_0_to_7_rule;
extern char *toggle_word_bits_8_to_15_rule_slot;
extern char toggle_word_bits_8_to_15_rule;
extern char *toggle_long_bits_0_to_7_rule_slot;
extern char toggle_long_bits_0_to_7_rule;
extern char *toggle_long_bits_8_to_15_rule_slot;
extern char toggle_long_bits_8_to_15_rule;
extern char *toggle_long_bits_16_to_23_rule_slot;
extern char toggle_long_bits_16_to_23_rule;
extern char *toggle_long_bits_24_to_31_rule_slot;
extern char toggle_long_bits_24_to_31_rule;
void __cdecl rule_mode_tables_d(int mode);

void __cdecl rule_mode_tables_d(int mode)
{
  if ( mode )
    toggle_word_bits_0_to_7_rule_slot = &xor_assign_byte_rule;
  else
    toggle_word_bits_0_to_7_rule_slot = &toggle_word_bits_0_to_7_rule;
  if ( mode )
    toggle_word_bits_8_to_15_rule_slot = &xor_assign_byte_rule;
  else
    toggle_word_bits_8_to_15_rule_slot = &toggle_word_bits_8_to_15_rule;
  if ( mode )
    toggle_long_bits_0_to_7_rule_slot = &xor_assign_byte_rule;
  else
    toggle_long_bits_0_to_7_rule_slot = &toggle_long_bits_0_to_7_rule;
  if ( mode )
    toggle_long_bits_8_to_15_rule_slot = &xor_assign_byte_rule;
  else
    toggle_long_bits_8_to_15_rule_slot = &toggle_long_bits_8_to_15_rule;
  if ( mode )
    toggle_long_bits_16_to_23_rule_slot = &xor_assign_byte_rule;
  else
    toggle_long_bits_16_to_23_rule_slot = &toggle_long_bits_16_to_23_rule;
  if ( mode )
    toggle_long_bits_24_to_31_rule_slot = &xor_assign_byte_rule;
  else
    toggle_long_bits_24_to_31_rule_slot = &toggle_long_bits_24_to_31_rule;
}
