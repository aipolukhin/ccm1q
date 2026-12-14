#include "compiler_abi.h"
#include "ir_actions.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"
#include "flow_blocks.h"
#include "expression_evaluation.h"
#include "expression_splitting.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

extern char str_bb_eret_unexpected_side[];
void end_block_with_return(SdsExpression *return_value)
{
  SdsExpression *temporary_copy;
  SdsExpression *value_temporary;
  SdsSourceFlowBlock *false_jump;
  SdsExpression *pending_effects;
  SdsExpression *comma_tail;
  int value_opcode;
  SdsSourceFlowBlock *return_block;
  SdsExpression *split_off_effects;
  SdsExpression *saved_value;

  split_off_effects = 0;
  if ( !return_value )
  {
preserve_return_value_during_effects:
    if ( split_off_effects )
    {
      value_temporary = make_temporary(&return_value->type_header);
      temporary_copy = copy_expression_tree(value_temporary);
      saved_value = make_assignment(EXPR_ASSIGN, temporary_copy, return_value);
      add_statement_expression(saved_value);
      add_statement_expression(split_off_effects);
      return_block = current_block;
      return_block->branch_kind = SDS_BRANCH_RETURN_VALUE;
      return_block->branch_expression = value_temporary;
    }
    else
    {
      return_block = current_block;
      return_block->branch_kind = SDS_BRANCH_RETURN_VALUE;
      return_block->branch_expression = return_value;
    }
    return_block->flags |= SDS_BLOCK_ENDED;
    return;
  }
  value_opcode = (char)return_value->opcode;
  if ( value_opcode == EXPR_COMMA_KEEP_OPERANDS || value_opcode == EXPR_COMMA )
  {
    pending_effects = return_value->effects_before_value;
    append_expression(current_block, return_value->left_operand);
    comma_tail = return_value->right_operand;
    if ( pending_effects )
    {
      if ( comma_tail->effects_before_value )
        pending_effects = make_comma_expression(EXPR_COMMA, comma_tail->effects_before_value, pending_effects);
      comma_tail->effects_before_value = pending_effects;
    }
    end_block_with_return(comma_tail);
    return;
  }
  if ( value_opcode != EXPR_CONDITIONAL && value_opcode != EXPR_CONDITIONAL_EFFECTS )
  {
    if ( remove_sides(return_value, &split_off_effects, EXPR_VOID, 0) )
      eval_en(return_value);
    return_value = hoist_comma_effects(&current_block, return_value, EXPR_VOID);
    goto preserve_return_value_during_effects;
  }
  if ( return_value->effects_before_value )
    report_internal_error(str_bb_eret_unexpected_side);
  false_jump = end_block_with_condition(return_value->left_operand);
  begin_flow_block();
  end_block_with_return(return_value->third_operand);
  begin_flow_block();
  set_jump_target(false_jump, current_block);
  end_block_with_return(return_value->right_operand);
}
