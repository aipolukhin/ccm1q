#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"
#include "flow_blocks.h"
#include "expression_evaluation.h"
#include "expression_splitting.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

extern char str_bb_ebcc_unexpected_side[];
extern char str_bb_ebcc[];
SdsSourceFlowBlock *end_block_with_condition(SdsExpression *condition)
{
  SdsExpression *temporary_copy;
  SdsExpression *saved_condition;
  SdsExpression *operand_temporary_copy;
  SdsExpression *saved_operand;
  SdsExpression *negated_operand;
  SdsTypeHeader condition_type;
  SdsExpression *condition_temporary;
  SdsSourceFlowBlock *branch_block;
  SdsExpression *split_off_effects;
  unsigned char constant_value;
  SdsSourceFlowBlock *test_jump;
  SdsSourceFlowBlock *true_block;
  SdsSourceFlowBlock *then_jump;
  SdsSourceFlowBlock *true_jump;
  SdsSourceFlowBlock *else_exit;
  SdsSourceFlowBlock *else_jump;
  SdsExpression *pending_effects;
  SdsExpression *comma_tail;
  int condition_opcode;
  SdsExpression *hoisted_condition;

  condition_opcode = (char)condition->opcode;
  if ( condition_opcode == EXPR_COMMA_KEEP_OPERANDS || condition_opcode == EXPR_COMMA )
  {
    pending_effects = condition->effects_before_value;
    append_expression(current_block, condition->left_operand);
    comma_tail = condition->right_operand;
    if ( pending_effects )
    {
      if ( comma_tail->effects_before_value )
        pending_effects = make_comma_expression(EXPR_COMMA, comma_tail->effects_before_value, pending_effects);
      comma_tail->effects_before_value = pending_effects;
    }
    return end_block_with_condition(comma_tail);
  }
  else if ( condition_opcode == EXPR_CONDITIONAL || condition_opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    if ( condition->effects_before_value )
      report_internal_error(str_bb_ebcc_unexpected_side);
    test_jump = end_block_with_condition(condition->left_operand);
    begin_flow_block();
    else_jump = end_block_with_condition(condition->third_operand);
    begin_flow_block();
    else_exit = end_block_with_pending_jump(current_block);
    begin_flow_block();
    true_block = current_block;
    true_jump = end_block_with_pending_jump(current_block);
    begin_flow_block();
    set_jump_target(test_jump, current_block);
    then_jump = end_block_with_condition(condition->right_operand);
    begin_flow_block();
    set_jump_target(else_jump, true_block);
    set_jump_target(else_exit, current_block);
    set_jump_target(then_jump, true_block);
    return true_jump;
  }
  else
  {
    split_off_effects = 0;
    if ( remove_sides(condition, &split_off_effects, EXPR_VOID, 0) )
      eval_en(condition);
    hoisted_condition = hoist_comma_effects(&current_block, condition, EXPR_VOID);
    if ( !hoisted_condition )
      report_internal_error(str_bb_ebcc);
    if ( constant_condition(hoisted_condition, &constant_value) )
    {
      if ( split_off_effects )
        append_expression(current_block, split_off_effects);
      if ( constant_value )
        return end_block_with_pending_jump(current_block);
      else
        return 0;
    }
    else
    {
      if ( split_off_effects )
      {
        if ( hoisted_condition->opcode == EXPR_LOGICAL_NOT )
        {
          negated_operand = hoisted_condition->left_operand;
          condition_type = negated_operand->type_header;
          condition_temporary = make_temporary(&condition_type);
          operand_temporary_copy = copy_expression_tree(condition_temporary);
          saved_operand = make_assignment(EXPR_ASSIGN, operand_temporary_copy, negated_operand);
          append_expression(current_block, saved_operand);
          append_expression(current_block, split_off_effects);
          hoisted_condition->left_operand = condition_temporary;
        }
        else
        {
          condition_type = hoisted_condition->type_header;
          condition_temporary = make_temporary(&condition_type);
          temporary_copy = copy_expression_tree(condition_temporary);
          saved_condition = make_assignment(EXPR_ASSIGN, temporary_copy, hoisted_condition);
          append_expression(current_block, saved_condition);
          append_expression(current_block, split_off_effects);
          hoisted_condition = condition_temporary;
        }
      }
      branch_block = current_block;
      branch_block->branch_kind = SDS_BRANCH_CONDITIONAL;
      branch_block->branch_expression = hoisted_condition;
      branch_block->flags |= SDS_BLOCK_ENDED;
      return current_block;
    }
  }
}
