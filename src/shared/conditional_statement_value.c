#include "compiler_abi.h"
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern int __cdecl bb_ebcc(int);
extern int bb_beg();
extern SdsAction *__cdecl add_statement_expression(int);
extern int __cdecl ccm1q_record_existing(int);
extern int current_block;
extern void __cdecl set_jump_target(int, int);
void __cdecl conditional_statement_value(int conditional_tree);

void __cdecl conditional_statement_value(int conditional_tree)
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
