#include "compiler_abi.h"
#include "flow_blocks.h"

SdsExpression *make_logical_not(SdsExpression *);
int bb_ebcc(int);
int bb_beg(void);
SdsAction *add_statement_expression(int);
int ccm1q_record_existing(int);
void set_jump_target(int, int);
void conditional_statement_value(int conditional_tree)
{
  const SdsExpression *conditional = (const SdsExpression *)conditional_tree;
  SdsExpression *negated_test;
  int false_jump;
  int end_jump;

  negated_test = make_logical_not((SdsExpression *)conditional->value_or_left);
  false_jump = bb_ebcc((int)negated_test);
  bb_beg();
  add_statement_expression(conditional->high_word_or_right);
  end_jump = ccm1q_record_existing((int)current_block);
  bb_beg();
  set_jump_target(false_jump, (int)current_block);
  add_statement_expression(conditional->flags_or_third);
  bb_beg();
  set_jump_target(end_jump, (int)current_block);
}
