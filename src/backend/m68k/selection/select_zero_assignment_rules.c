#include "m68k_selection.h"

extern SdsInstructionRule *assign_rules;
extern SdsInstructionRule byte_clear_alternate_assignment_rule;
extern SdsInstructionRule rule_byte_assign_form;
extern SdsInstructionRule *clear_word_assignment_rule_slot;
extern SdsInstructionRule word_clear_alternate_assignment_rule;
extern SdsInstructionRule clear_word_data_operand_rule;
extern SdsInstructionRule *clear_long_assignment_rule_slot;
extern SdsInstructionRule move_quick_alternate_assignment_rule;
extern SdsInstructionRule clear_long_data_operand_rule;

void select_zero_assignment_rules(int use_volatile_rules)
{
  if (use_volatile_rules)
  {
    assign_rules = &byte_clear_alternate_assignment_rule;
    clear_word_assignment_rule_slot = &word_clear_alternate_assignment_rule;
    clear_long_assignment_rule_slot = &move_quick_alternate_assignment_rule;
    return;
  }

  assign_rules = &rule_byte_assign_form;
  clear_word_assignment_rule_slot = &clear_word_data_operand_rule;
  clear_long_assignment_rule_slot = &clear_long_data_operand_rule;
}
