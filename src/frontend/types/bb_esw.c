#include "compiler_abi.h"
#include "flow_blocks.h"
#include "expression_evaluation.h"
#include "expression_splitting.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

unsigned short *copy_expression_tree(unsigned int *);
SdsAction *append_expression(int, int);
int is_simple_address(int);
unsigned int make_comma_expression(int, int, int);
int ccm_template_error(char *Source);
extern char str_bb_esw_unexpected_side[];
unsigned int bb_esw_conditional(int, SdsExpression *, int);
int remove_sides(SdsTypeHeader *, unsigned int *, int, int);
unsigned int make_temporary(SdsTypeHeader *type_header);
unsigned int make_assignment(int, unsigned short *, SdsExpression *node);
int return_third(int, int, int);
unsigned int *bb_esw(int switch_record, SdsExpression *selector)
{
  unsigned short *temporary_copy;
  int saved_with_effects;
  SdsExpression *branch_value;
  SdsExpression *address_copy;
  SdsTypeHeader value_type;
  int saved_value;
  SdsExpression *value_temporary;
  unsigned int pending_effects;
  SdsExpression *comma_tail;
  SdsExpression *operand_copy;
  int value_opcode;
  SdsSourceFlowBlock *exit_block;
  int split_off_effects;

  split_off_effects = 0;
  if ( selector )
  {
    value_opcode = (char)selector->opcode;
    if ( (backend_opcode_class_flags[value_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 && is_simple_address(selector->value_or_left) )
    {
      operand_copy = (SdsExpression *)copy_expression_tree((unsigned int *)selector->value_or_left);
      append_expression((int)current_block, (int)selector);
      selector = operand_copy;
      value_opcode = (char)operand_copy->opcode;
    }
    if ( value_opcode == EXPR_COMMA_KEEP_OPERANDS || value_opcode == EXPR_COMMA )
    {
      pending_effects = selector->pending_effects;
      append_expression((int)current_block, selector->value_or_left);
      comma_tail = (SdsExpression *)selector->high_word_or_right;
      if ( pending_effects )
      {
        if ( comma_tail->pending_effects )
          pending_effects = make_comma_expression(EXPR_COMMA, comma_tail->pending_effects, pending_effects);
        comma_tail->pending_effects = pending_effects;
      }
      return bb_esw(switch_record, comma_tail);
    }
    if ( value_opcode == EXPR_CONDITIONAL || value_opcode == EXPR_CONDITIONAL_EFFECTS )
    {
      if ( selector->pending_effects )
        ccm_template_error(str_bb_esw_unexpected_side);
      return (unsigned int *)bb_esw_conditional(switch_record, selector, split_off_effects);
    }
    if ( remove_sides(&selector->type_header, &split_off_effects, 4, 0) )
      eval_en(selector);
    selector = hoist_comma_effects(&current_block, selector, EXPR_VOID);
    if ( selector )
    {
      value_opcode = (char)selector->opcode;
      if ( value_opcode == EXPR_CONDITIONAL || value_opcode == EXPR_CONDITIONAL_EFFECTS )
        return (unsigned int *)bb_esw_conditional(switch_record, selector, split_off_effects);
    }
  }
  if ( split_off_effects )
  {
    value_type = selector->type_header;
    value_temporary = (SdsExpression *)make_temporary(&value_type);
    temporary_copy = copy_expression_tree((unsigned int *)value_temporary);
    saved_value = make_assignment(EXPR_ASSIGN, temporary_copy, selector);
    saved_with_effects = make_comma_expression(EXPR_COMMA, saved_value, split_off_effects);
    append_expression((int)current_block, saved_with_effects);
    selector = value_temporary;
  }
  if ( selector && (backend_opcode_class_flags[(char)selector->opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 && is_simple_address(selector->value_or_left) )
  {
    address_copy = (SdsExpression *)copy_expression_tree((unsigned int *)selector->value_or_left);
    append_expression((int)current_block, (int)selector);
    selector = address_copy;
  }
  exit_block = current_block;
  exit_block->branch_kind = SDS_BRANCH_SWITCH;
  branch_value = (SdsExpression *)return_third((int)current_block, 0, (int)selector);
  exit_block->branch_expression = branch_value;
  exit_block->case_table = (SdsSourceBranchTable *)switch_record;
  exit_block->flags |= SDS_BLOCK_ENDED;
  exit_block->branch_target = 0;
  return (unsigned int *)exit_block;
}
