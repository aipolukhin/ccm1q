#include "compiler_abi.h"
#include "ir_actions.h"
#include "expression_operands.h"
#include "flow_blocks.h"
#include "record_copy.h"
#include "compiler_operators.h"

SdsSourceFlowBlock *bb_esw_conditional(SdsSourceBranchTable *switch_record, SdsExpression *conditional,
                                       SdsExpression *split_effects)
{
  SdsExpression *temporary_copy_first;
  SdsExpression *temporary_copy_second;
  SdsExpression *third_operand;
  SdsExpression *second_operand;
  SdsSourceFlowBlock *condition_jump;
  SdsTypeHeader conditional_type;
  SdsExpression *assignment;
  SdsSourceFlowBlock *join_jump;
  SdsExpression *temporary;

  copy_type_header(&conditional_type, conditional);
  temporary = make_temporary(&conditional_type);
  condition_jump = end_block_with_condition(conditional->left_operand);
  begin_flow_block();
  third_operand = conditional->third_operand;
  temporary_copy_first = copy_expression_tree(temporary);
  assignment = make_assignment(EXPR_ASSIGN, temporary_copy_first, third_operand);
  add_statement_expression(assignment);
  join_jump = end_block_with_pending_jump(current_block);
  begin_flow_block();
  set_jump_target(condition_jump, current_block);
  second_operand = conditional->right_operand;
  temporary_copy_second = copy_expression_tree(temporary);
  assignment = make_assignment(EXPR_ASSIGN, temporary_copy_second, second_operand);
  add_statement_expression(assignment);
  begin_flow_block();
  set_jump_target(join_jump, current_block);
  add_statement_expression(split_effects);
  return bb_esw(switch_record, temporary);
}
