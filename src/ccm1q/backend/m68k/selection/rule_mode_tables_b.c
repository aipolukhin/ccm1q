#include "compiler_abi.h"
extern char *ccm1q_ref_and_assign_rules_table;
extern char ccm1q_ref_and_assign_forms;
extern char ccm1q_ref_and_assign_supplementary_forms;
extern char *clear_word_bits_0_to_7_rule_slot;
extern char and_assign_byte_rule;
extern char clear_word_bits_0_to_7_rule;
extern char *clear_word_bits_8_to_15_rule_slot;
extern char clear_word_bits_8_to_15_rule;
extern char *clear_long_bits_0_to_7_rule_slot;
extern char clear_long_bits_0_to_7_rule;
extern char *clear_long_bits_8_to_15_rule_slot;
extern char clear_long_bits_8_to_15_rule;
extern char *clear_long_bits_16_to_23_rule_slot;
extern char clear_long_bits_16_to_23_rule;
extern char *clear_long_bits_24_to_31_rule_slot;
extern char clear_long_bits_24_to_31_rule;
void __cdecl rule_mode_tables_b(int mode);

void __cdecl rule_mode_tables_b(int mode)
{
  if ( mode )
    ccm1q_ref_and_assign_rules_table = &ccm1q_ref_and_assign_forms;
  else
    ccm1q_ref_and_assign_rules_table = &ccm1q_ref_and_assign_supplementary_forms;
  if ( mode )
    clear_word_bits_0_to_7_rule_slot = &and_assign_byte_rule;
  else
    clear_word_bits_0_to_7_rule_slot = &clear_word_bits_0_to_7_rule;
  if ( mode )
    clear_word_bits_8_to_15_rule_slot = &and_assign_byte_rule;
  else
    clear_word_bits_8_to_15_rule_slot = &clear_word_bits_8_to_15_rule;
  if ( mode )
    clear_long_bits_0_to_7_rule_slot = &and_assign_byte_rule;
  else
    clear_long_bits_0_to_7_rule_slot = &clear_long_bits_0_to_7_rule;
  if ( mode )
    clear_long_bits_8_to_15_rule_slot = &and_assign_byte_rule;
  else
    clear_long_bits_8_to_15_rule_slot = &clear_long_bits_8_to_15_rule;
  if ( mode )
    clear_long_bits_16_to_23_rule_slot = &and_assign_byte_rule;
  else
    clear_long_bits_16_to_23_rule_slot = &clear_long_bits_16_to_23_rule;
  if ( mode )
    clear_long_bits_24_to_31_rule_slot = &and_assign_byte_rule;
  else
    clear_long_bits_24_to_31_rule_slot = &clear_long_bits_24_to_31_rule;
}
