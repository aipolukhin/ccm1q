#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern int __cdecl bb_ebcc(int);
extern int bb_beg();
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsAction *__cdecl add_statement_expression(int);
extern int __cdecl ccm1q_record_existing(int);
extern int current_block;
extern void __cdecl set_jump_target(int jump_block, int target_block);
extern unsigned int *__cdecl bb_esw(int, SdsExpression *);
unsigned int *__cdecl bb_esw_conditional(int switch_record, unsigned int *conditional, int split_effects);

unsigned int *__cdecl bb_esw_conditional(int switch_record, unsigned int *conditional, int split_effects)
{
  SdsExpression *temporary_copy_first;
  SdsExpression *temporary_copy_second;
  SdsExpression *third_operand;
  SdsExpression *second_operand;
  int condition_jump;
  SdsTypeHeader conditional_type;
  SdsExpression *assignment;
  int join_jump;
  SdsExpression *temporary;

  copy_words8(&conditional_type, conditional);
  temporary = make_temporary(&conditional_type);
  condition_jump = bb_ebcc(conditional[7]);
  bb_beg();
  third_operand = (SdsExpression *)conditional[9];
  temporary_copy_first = copy_expression_tree(temporary);
  assignment = make_assignment(EXPR_ASSIGN, temporary_copy_first, third_operand);
  add_statement_expression((int)assignment);
  join_jump = ccm1q_record_existing(current_block);
  bb_beg();
  set_jump_target(condition_jump, current_block);
  second_operand = (SdsExpression *)conditional[8];
  temporary_copy_second = copy_expression_tree(temporary);
  assignment = make_assignment(EXPR_ASSIGN, temporary_copy_second, second_operand);
  add_statement_expression((int)assignment);
  bb_beg();
  set_jump_target(join_jump, current_block);
  add_statement_expression(split_effects);
  return bb_esw(switch_record, temporary);
}
