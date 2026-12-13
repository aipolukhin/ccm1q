#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsAction *__cdecl append_expression(int, int);
extern int current_block;
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_ebcc_unexpected_side[];
extern int bb_beg();
extern int __cdecl ccm1q_record_existing(int);
extern void __cdecl set_jump_target(int, int);
extern int __cdecl eval_en(ccm1q_expression_view *destination);
extern int __cdecl remove_sides(SdsTypeHeader *, SdsExpression **, int, int);
extern int __cdecl hoist_comma_effects(int *, int, int);
extern char str_bb_ebcc[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern int __cdecl return_third(int, int, int);
extern int __cdecl constant_condition(int, unsigned char *);
int __cdecl bb_ebcc(ccm1q_expression_view *condition);

int __cdecl bb_ebcc(ccm1q_expression_view *condition)
{
  SdsExpression *temporary_copy;
  SdsExpression *saved_condition;
  SdsExpression *operand_temporary_copy;
  SdsExpression *saved_operand;
  int branch_condition;
  SdsExpression *negated_operand;
  SdsTypeHeader condition_type;
  SdsExpression *condition_temporary;
  int branch_block;
  SdsExpression *split_off_effects;
  unsigned char constant_value[4];
  int test_jump;
  int true_block;
  int then_jump;
  int true_jump;
  int else_exit;
  int else_jump;
  SdsExpression *pending_effects;
  ccm1q_u32 comma_tail;
  int condition_opcode;
  SdsExpression *hoisted_condition;

  condition_opcode = (char)condition->opcode;
  if ( condition_opcode == EXPR_COMMA_KEEP_OPERANDS || condition_opcode == EXPR_COMMA )
  {
    pending_effects = (SdsExpression *)condition->pending_effects;
    append_expression(current_block, condition->value_or_left);
    comma_tail = condition->high_word_or_right;
    if ( pending_effects )
    {
      if ( *(unsigned int *)(comma_tail + 16) )
        pending_effects = make_comma_expression(EXPR_COMMA, *(SdsExpression **)(comma_tail + 16), pending_effects);
      *(unsigned int *)(comma_tail + 16) = pending_effects;
    }
    return bb_ebcc(comma_tail);
  }
  else if ( condition_opcode == EXPR_CONDITIONAL || condition_opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    if ( condition->pending_effects )
      ccm_template_error(str_bb_ebcc_unexpected_side);
    test_jump = bb_ebcc(condition->value_or_left);
    bb_beg();
    else_jump = bb_ebcc(condition->third_or_mode);
    bb_beg();
    else_exit = ccm1q_record_existing(current_block);
    bb_beg();
    true_block = current_block;
    true_jump = ccm1q_record_existing(current_block);
    bb_beg();
    set_jump_target(test_jump, current_block);
    then_jump = bb_ebcc(condition->high_word_or_right);
    bb_beg();
    set_jump_target(else_jump, true_block);
    set_jump_target(else_exit, current_block);
    set_jump_target(then_jump, true_block);
    return true_jump;
  }
  else
  {
    split_off_effects = 0;
    if ( remove_sides((SdsTypeHeader *)condition, &split_off_effects, 4, 0) )
      eval_en(condition);
    hoisted_condition = (SdsExpression *)hoist_comma_effects(&current_block, (int)condition, 4);
    if ( !hoisted_condition )
      ccm_template_error(str_bb_ebcc);
    if ( constant_condition((int)hoisted_condition, constant_value) )
    {
      if ( split_off_effects )
        append_expression(current_block, (int)split_off_effects);
      if ( constant_value[0] )
        return ccm1q_record_existing(current_block);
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
          copy_words8(&condition_type, negated_operand);
          condition_temporary = make_temporary(&condition_type);
          operand_temporary_copy = copy_expression_tree(condition_temporary);
          saved_operand = make_assignment(EXPR_ASSIGN, operand_temporary_copy, negated_operand);
          append_expression(current_block, (int)saved_operand);
          append_expression(current_block, (int)split_off_effects);
          hoisted_condition->value_or_left = (unsigned int)condition_temporary;
        }
        else
        {
          copy_words8(&condition_type, hoisted_condition);
          condition_temporary = make_temporary(&condition_type);
          temporary_copy = copy_expression_tree(condition_temporary);
          saved_condition = make_assignment(EXPR_ASSIGN, temporary_copy, hoisted_condition);
          append_expression(current_block, (int)saved_condition);
          append_expression(current_block, (int)split_off_effects);
          hoisted_condition = condition_temporary;
        }
      }
      branch_block = current_block;
      *(unsigned char *)(current_block + 36) = 3;
      branch_condition = return_third(current_block, 0, (int)hoisted_condition);
      *(unsigned int *)(branch_block + 48) = branch_condition;
      *(unsigned int *)(branch_block + 4) |= 8u;
      return current_block;
    }
  }
}
