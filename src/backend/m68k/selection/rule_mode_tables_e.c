#include "compiler_abi.h"

extern char *assign_rules;
extern char byte_clear_alternate_assignment_rule;
extern char rule_byte_assign_form;
extern char *clear_word_assignment_rule_slot;
extern char word_clear_alternate_assignment_rule;
extern char rule_direct_move_assignment_forms_choice_4;
extern char *clear_long_assignment_rule_slot;
extern char move_quick_alternate_assignment_rule;
extern char rule_direct_move_assignment_forms_choice_11;
void rule_mode_tables_e(int mode)
{
  if ( mode )
    assign_rules = &byte_clear_alternate_assignment_rule;
  else
    assign_rules = &rule_byte_assign_form;
  if ( mode )
    clear_word_assignment_rule_slot = &word_clear_alternate_assignment_rule;
  else
    clear_word_assignment_rule_slot = &rule_direct_move_assignment_forms_choice_4;
  if ( mode )
    clear_long_assignment_rule_slot = &move_quick_alternate_assignment_rule;
  else
    clear_long_assignment_rule_slot = &rule_direct_move_assignment_forms_choice_11;
}
