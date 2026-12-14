#include "compiler_abi.h"
#include "flow_blocks.h"
#include "expression_evaluation.h"
#include "expression_splitting.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

SdsAction *append_expression(int, int);
SdsExpression *make_comma_expression(int, SdsExpression *, SdsExpression *);
int ccm_template_error(char *Source);
extern char str_bb_ebcc_unexpected_side[];
int bb_beg(void);
int ccm1q_record_existing(int);
void set_jump_target(int, int);
int remove_sides(SdsTypeHeader *, SdsExpression **, int, int);
extern char str_bb_ebcc[];
SdsExpression *make_temporary(SdsTypeHeader *type_header);
SdsExpression *copy_expression_tree(unsigned int *);
SdsExpression *make_assignment(int, SdsExpression *, SdsExpression *node);
int return_third(int, int, int);
int constant_condition(int, unsigned char *);
int bb_ebcc(ccm1q_expression_view *condition)
{
  SdsExpression *temporary_copy;
  SdsExpression *saved_condition;
  SdsExpression *operand_temporary_copy;
  SdsExpression *saved_operand;
  SdsExpression *branch_condition;
  SdsExpression *negated_operand;
  SdsTypeHeader condition_type;
  SdsExpression *condition_temporary;
  SdsSourceFlowBlock *branch_block;
  SdsExpression *split_off_effects;
  unsigned char constant_value[4];
  int test_jump;
  int true_block;
  int then_jump;
  int true_jump;
  int else_exit;
  int else_jump;
  SdsExpression *pending_effects;
  SdsExpression *comma_tail;
  int condition_opcode;
  SdsExpression *hoisted_condition;

  condition_opcode = (char)condition->opcode;
  if ( condition_opcode == EXPR_COMMA_KEEP_OPERANDS || condition_opcode == EXPR_COMMA )
  {
    pending_effects = (SdsExpression *)condition->pending_effects;
    append_expression((int)current_block, condition->value_or_left);
    comma_tail = (SdsExpression *)condition->high_word_or_right;
    if ( pending_effects )
    {
      if ( comma_tail->pending_effects )
        pending_effects = make_comma_expression(EXPR_COMMA, (SdsExpression *)comma_tail->pending_effects, pending_effects);
      comma_tail->pending_effects = (unsigned int)pending_effects;
    }
    return bb_ebcc((ccm1q_expression_view *)comma_tail);
  }
  else if ( condition_opcode == EXPR_CONDITIONAL || condition_opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    if ( condition->pending_effects )
      ccm_template_error(str_bb_ebcc_unexpected_side);
    test_jump = bb_ebcc((ccm1q_expression_view *)condition->value_or_left);
    bb_beg();
    else_jump = bb_ebcc((ccm1q_expression_view *)condition->third_or_mode);
    bb_beg();
    else_exit = ccm1q_record_existing((int)current_block);
    bb_beg();
    true_block = (int)current_block;
    true_jump = ccm1q_record_existing((int)current_block);
    bb_beg();
    set_jump_target(test_jump, (int)current_block);
    then_jump = bb_ebcc((ccm1q_expression_view *)condition->high_word_or_right);
    bb_beg();
    set_jump_target(else_jump, true_block);
    set_jump_target(else_exit, (int)current_block);
    set_jump_target(then_jump, true_block);
    return true_jump;
  }
  else
  {
    split_off_effects = 0;
    if ( remove_sides((SdsTypeHeader *)condition, &split_off_effects, 4, 0) )
      eval_en((SdsExpression *)condition);
    hoisted_condition = hoist_comma_effects(&current_block, (SdsExpression *)condition, EXPR_VOID);
    if ( !hoisted_condition )
      ccm_template_error(str_bb_ebcc);
    if ( constant_condition((int)hoisted_condition, constant_value) )
    {
      if ( split_off_effects )
        append_expression((int)current_block, (int)split_off_effects);
      if ( constant_value[0] )
        return ccm1q_record_existing((int)current_block);
      else
        return 0;
    }
    else
    {
      if ( split_off_effects )
      {
        if ( hoisted_condition->opcode == EXPR_LOGICAL_NOT )
        {
          negated_operand = (SdsExpression *)hoisted_condition->value_or_left;
          condition_type = negated_operand->type_header;
          condition_temporary = make_temporary(&condition_type);
          operand_temporary_copy = copy_expression_tree((unsigned int *)condition_temporary);
          saved_operand = make_assignment(EXPR_ASSIGN, operand_temporary_copy, negated_operand);
          append_expression((int)current_block, (int)saved_operand);
          append_expression((int)current_block, (int)split_off_effects);
          hoisted_condition->value_or_left = (unsigned int)condition_temporary;
        }
        else
        {
          condition_type = hoisted_condition->type_header;
          condition_temporary = make_temporary(&condition_type);
          temporary_copy = copy_expression_tree((unsigned int *)condition_temporary);
          saved_condition = make_assignment(EXPR_ASSIGN, temporary_copy, hoisted_condition);
          append_expression((int)current_block, (int)saved_condition);
          append_expression((int)current_block, (int)split_off_effects);
          hoisted_condition = condition_temporary;
        }
      }
      branch_block = (int)current_block;
      branch_block->branch_kind = SDS_BRANCH_CONDITIONAL;
      branch_condition = (SdsExpression *)return_third((int)current_block, 0, (int)hoisted_condition);
      branch_block->branch_expression = branch_condition;
      branch_block->flags |= SDS_BLOCK_ENDED;
      return (int)current_block;
    }
  }
}
