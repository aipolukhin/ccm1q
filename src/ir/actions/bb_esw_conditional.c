#include "compiler_abi.h"
#include "expression_operands.h"
#include "flow_blocks.h"
#include "record_copy.h"
#include "compiler_operators.h"

SdsExpression *make_temporary(SdsTypeHeader *type_header);
int bb_ebcc(int);
int bb_beg(void);
SdsAction *add_statement_expression(int);
int ccm1q_record_existing(int);
void set_jump_target(int jump_block, int target_block);
SdsSourceFlowBlock *bb_esw_conditional(SdsSourceBranchTable *switch_record, SdsExpression *conditional,
                                       SdsExpression *split_effects)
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

  copy_type_header(&conditional_type, conditional);
  temporary = make_temporary(&conditional_type);
  condition_jump = bb_ebcc((int)conditional->left_operand);
  bb_beg();
  third_operand = conditional->third_operand;
  temporary_copy_first = copy_expression_tree(temporary);
  assignment = make_assignment(EXPR_ASSIGN, temporary_copy_first, third_operand);
  add_statement_expression((int)assignment);
  join_jump = ccm1q_record_existing((int)current_block);
  bb_beg();
  set_jump_target(condition_jump, (int)current_block);
  second_operand = conditional->right_operand;
  temporary_copy_second = copy_expression_tree(temporary);
  assignment = make_assignment(EXPR_ASSIGN, temporary_copy_second, second_operand);
  add_statement_expression((int)assignment);
  bb_beg();
  set_jump_target(join_jump, (int)current_block);
  add_statement_expression((int)split_effects);
  return bb_esw(switch_record, temporary);
}
