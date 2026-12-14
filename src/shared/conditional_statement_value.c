#include "compiler_abi.h"
#include "ir_actions.h"
#include "expression_operands.h"
#include "flow_blocks.h"

void conditional_statement_value(const SdsExpression *conditional)
{
  SdsExpression *negated_test;
  SdsSourceFlowBlock *false_jump;
  SdsSourceFlowBlock *end_jump;

  negated_test = make_logical_not(conditional->left_operand);
  false_jump = end_block_with_condition(negated_test);
  begin_flow_block();
  add_statement_expression(conditional->right_operand);
  end_jump = end_block_with_pending_jump(current_block);
  begin_flow_block();
  set_jump_target(false_jump, current_block);
  add_statement_expression(conditional->third_operand);
  begin_flow_block();
  set_jump_target(end_jump, current_block);
}
