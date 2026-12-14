#include "m68k_selection.h"

extern SdsInstructionRule *btst_bit_test_rule_slot;
extern SdsInstructionRule test_word_low_byte_bit_in_memory_rule;

void select_bit_test_rules(int use_volatile_rules)
{
  btst_bit_test_rule_slot = use_volatile_rules ? 0 : &test_word_low_byte_bit_in_memory_rule;
}
