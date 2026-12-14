#include "compiler_abi.h"
#include "expression_operands.h"
#include "flow_blocks.h"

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

  negated_test = make_logical_not(conditional->left_operand);
  false_jump = bb_ebcc((int)negated_test);
  bb_beg();
  add_statement_expression((int)conditional->right_operand);
  end_jump = ccm1q_record_existing((int)current_block);
  bb_beg();
  set_jump_target(false_jump, (int)current_block);
  add_statement_expression((int)conditional->third_operand);
  bb_beg();
  set_jump_target(end_jump, (int)current_block);
}
