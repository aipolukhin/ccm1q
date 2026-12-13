#include "compiler_abi.h"
#include "expression_evaluation.h"
#include "expression_splitting.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

SdsExpression *make_temporary(SdsTypeHeader *type_header);
SdsExpression *copy_expression_tree(SdsExpression *);
SdsExpression *make_assignment(int, SdsExpression *, SdsExpression *node);
SdsAction *add_statement_expression(int);
extern int current_block;
int return_third(int, int, int);
SdsAction *append_expression(int, int);
SdsExpression *make_comma_expression(int, SdsExpression *, SdsExpression *);
int remove_sides(SdsTypeHeader *, SdsExpression **, int, int);
int ccm_template_error(char *Source);
extern char str_bb_eret_unexpected_side[];
int bb_ebcc(ccm1q_expression_view *);
int bb_beg(void);
void set_jump_target(int, int);
int bb_eret(SdsExpression *return_value)
{
  SdsExpression *temporary_copy;
  SdsExpression *value_temporary;
  int false_jump;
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
      add_statement_expression((int)saved_value);
      add_statement_expression((int)split_off_effects);
      return_block = (SdsSourceFlowBlock *)current_block;
      return_block->branch_kind = SDS_BRANCH_RETURN_VALUE;
      return_block->branch_expression = (SdsExpression *)return_third(current_block, 0, (int)value_temporary);
    }
    else
    {
      return_block = (SdsSourceFlowBlock *)current_block;
      return_block->branch_kind = SDS_BRANCH_RETURN_VALUE;
      return_block->branch_expression = (SdsExpression *)return_third(current_block, 0, (int)return_value);
    }
    return_block->flags |= SDS_BLOCK_ENDED;
    return (int)return_block;
  }
  value_opcode = (char)return_value->opcode;
  if ( value_opcode == EXPR_COMMA_KEEP_OPERANDS || value_opcode == EXPR_COMMA )
  {
    pending_effects = (SdsExpression *)return_value->pending_effects;
    append_expression(current_block, return_value->value_or_left);
    comma_tail = (SdsExpression *)return_value->high_word_or_right;
    if ( pending_effects )
    {
      if ( comma_tail->pending_effects )
        pending_effects = make_comma_expression(EXPR_COMMA, (SdsExpression *)comma_tail->pending_effects, pending_effects);
      comma_tail->pending_effects = (unsigned int)pending_effects;
    }
    return bb_eret(comma_tail);
  }
  if ( value_opcode != EXPR_CONDITIONAL && value_opcode != EXPR_CONDITIONAL_EFFECTS )
  {
    if ( remove_sides(&return_value->type_header, &split_off_effects, 4, 0) )
      eval_en(return_value);
    return_value = hoist_comma_effects(&current_block, return_value, EXPR_VOID);
    goto preserve_return_value_during_effects;
  }
  if ( return_value->pending_effects )
    ccm_template_error(str_bb_eret_unexpected_side);
  false_jump = bb_ebcc((ccm1q_expression_view *)return_value->value_or_left);
  bb_beg();
  bb_eret((SdsExpression *)return_value->flags_or_third);
  bb_beg();
  set_jump_target(false_jump, current_block);
  return bb_eret((SdsExpression *)return_value->high_word_or_right);
}
