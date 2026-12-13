#include "compiler_abi.h"
extern char *ccm1q_ref_or_assign_rules_table;
extern char or_assign_byte_alternate_rule;
extern char ccm1q_ref_or_assign_forms;
extern char *set_word_bits_0_to_7_rule_slot;
extern char or_assign_byte_rule;
extern char set_word_bits_0_to_7_rule;
extern char *set_word_bits_8_to_15_rule_slot;
extern char set_word_bits_8_to_15_rule;
extern char *set_long_bits_0_to_7_rule_slot;
extern char set_long_bits_0_to_7_rule;
extern char *set_long_bits_8_to_15_rule_slot;
extern char set_long_bits_8_to_15_rule;
extern char *set_long_bits_16_to_23_rule_slot;
extern char set_long_bits_16_to_23_rule;
extern char *set_long_bits_24_to_31_rule_slot;
extern char set_long_bits_24_to_31_rule;
void __cdecl rule_mode_tables_c(int mode);

void __cdecl rule_mode_tables_c(int mode)
{
  if ( mode )
    ccm1q_ref_or_assign_rules_table = &or_assign_byte_alternate_rule;
  else
    ccm1q_ref_or_assign_rules_table = &ccm1q_ref_or_assign_forms;
  if ( mode )
    set_word_bits_0_to_7_rule_slot = &or_assign_byte_rule;
  else
    set_word_bits_0_to_7_rule_slot = &set_word_bits_0_to_7_rule;
  if ( mode )
    set_word_bits_8_to_15_rule_slot = &or_assign_byte_rule;
  else
    set_word_bits_8_to_15_rule_slot = &set_word_bits_8_to_15_rule;
  if ( mode )
    set_long_bits_0_to_7_rule_slot = &or_assign_byte_rule;
  else
    set_long_bits_0_to_7_rule_slot = &set_long_bits_0_to_7_rule;
  if ( mode )
    set_long_bits_8_to_15_rule_slot = &or_assign_byte_rule;
  else
    set_long_bits_8_to_15_rule_slot = &set_long_bits_8_to_15_rule;
  if ( mode )
    set_long_bits_16_to_23_rule_slot = &or_assign_byte_rule;
  else
    set_long_bits_16_to_23_rule_slot = &set_long_bits_16_to_23_rule;
  if ( mode )
    set_long_bits_24_to_31_rule_slot = &or_assign_byte_rule;
  else
    set_long_bits_24_to_31_rule_slot = &set_long_bits_24_to_31_rule;
}
