#include "compiler_abi.h"

extern char *delegate_integers_and_pointers_operand_rules_table;
extern char scaled_index_forms_supplementary_forms;
extern char *scaled_index_identity_rule_slot;
extern char scaled_index_forms_supplementary_forms_2;
extern int word_scale_by_eight_rule_slot;
extern char word_scale_by_eight_rule;
extern int scaled_index_delegate_rule_slot;
extern char delegate_integers_and_pointers_forms;
extern int long_scale_by_two_rule_slot;
extern char long_scale_by_two_rule;
extern int long_scale_by_four_rule_slot;
extern char long_scale_by_four_rule;
extern int long_scale_by_eight_rule_slot;
extern char long_scale_by_eight_rule;
extern int long_scaled_index_identity_rule_slot;
extern char scaled_index_long_identity_rule;
extern char *add_or_delegate_word_or_long_integers_and_pointers_operand_rules_2_table;
extern char scaled_index_forms_supplementary_forms_4;
extern char *scaled_index_displacement_rule_slot;
extern char scaled_index_forms_supplementary_forms_3;
extern int word_or_long_index_delegate_rule_slot;
extern char delegate_word_or_long_integers_and_pointers_forms;
void select_scaled_index_forms(void)
{
  delegate_integers_and_pointers_operand_rules_table = &scaled_index_forms_supplementary_forms;
  scaled_index_identity_rule_slot = &scaled_index_forms_supplementary_forms_2;
  word_scale_by_eight_rule_slot = (int)&word_scale_by_eight_rule;
  scaled_index_delegate_rule_slot = (int)&delegate_integers_and_pointers_forms;
  long_scale_by_two_rule_slot = (int)&long_scale_by_two_rule;
  long_scale_by_four_rule_slot = (int)&long_scale_by_four_rule;
  long_scale_by_eight_rule_slot = (int)&long_scale_by_eight_rule;
  long_scaled_index_identity_rule_slot = (int)&scaled_index_long_identity_rule;
  add_or_delegate_word_or_long_integers_and_pointers_operand_rules_2_table = &scaled_index_forms_supplementary_forms_4;
  scaled_index_displacement_rule_slot = &scaled_index_forms_supplementary_forms_3;
  word_or_long_index_delegate_rule_slot = (int)&delegate_word_or_long_integers_and_pointers_forms;
}
