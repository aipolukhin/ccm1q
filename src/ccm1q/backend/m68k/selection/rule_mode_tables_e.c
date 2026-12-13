#include "compiler_abi.h"
extern char *assign_rules;
extern char byte_clear_alternate_assignment_rule;
extern char ccm1q_ref_assign_supplementary_forms;
extern char *clear_word_assignment_rule_slot;
extern char word_clear_alternate_assignment_rule;
extern char clear_word_assignment_rule;
extern char *clear_long_assignment_rule_slot;
extern char move_quick_alternate_assignment_rule;
extern char clear_long_assignment_rule;
void __cdecl rule_mode_tables_e(int mode);

void __cdecl rule_mode_tables_e(int mode)
{
  if ( mode )
    assign_rules = &byte_clear_alternate_assignment_rule;
  else
    assign_rules = &ccm1q_ref_assign_supplementary_forms;
  if ( mode )
    clear_word_assignment_rule_slot = &word_clear_alternate_assignment_rule;
  else
    clear_word_assignment_rule_slot = &clear_word_assignment_rule;
  if ( mode )
    clear_long_assignment_rule_slot = &move_quick_alternate_assignment_rule;
  else
    clear_long_assignment_rule_slot = &clear_long_assignment_rule;
}
