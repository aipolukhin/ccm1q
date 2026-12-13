#include "compiler_abi.h"

SdsExpression *make_logical_not(SdsExpression *);
int bb_ebcc(int);
int bb_beg(void);
SdsAction *add_statement_expression(int);
int ccm1q_record_existing(int);
extern int current_block;
void set_jump_target(int, int);
void conditional_statement_value(int conditional_tree)
{
  SdsExpression *negated_test;
  int false_jump;
  int end_jump;

  negated_test = make_logical_not(*(SdsExpression **)(conditional_tree + 28));
  false_jump = bb_ebcc((int)negated_test);
  bb_beg();
  add_statement_expression(*(unsigned int *)(conditional_tree + 32));
  end_jump = ccm1q_record_existing(current_block);
  bb_beg();
  set_jump_target(false_jump, current_block);
  add_statement_expression(*(unsigned int *)(conditional_tree + 36));
  bb_beg();
  set_jump_target(end_jump, current_block);
}
