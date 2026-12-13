#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern SdsAction *__cdecl append_expression(int, int);
extern int current_block;
extern int __cdecl is_simple_address(int);
extern unsigned int __cdecl make_comma_expression(int, int, int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_esw_unexpected_side[];
extern unsigned int __cdecl bb_esw_conditional(int, SdsExpression *, int);
extern unsigned int __cdecl eval_en(SdsExpression *);
extern int __cdecl remove_sides(SdsTypeHeader *, unsigned int *, int, int);
extern unsigned int __cdecl hoist_comma_effects(int *, SdsExpression *, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl make_temporary(SdsTypeHeader *type_header);
extern unsigned int __cdecl make_assignment(int, unsigned short *, SdsExpression *node);
extern int __cdecl return_third(int, int, int);
unsigned int *__cdecl bb_esw(int switch_record, SdsExpression *selector);

unsigned int *__cdecl bb_esw(int switch_record, SdsExpression *selector)
{
  unsigned int *exit_result;
  unsigned short *temporary_copy;
  int saved_with_effects;
  int branch_value;
  SdsExpression *address_copy;
  SdsTypeHeader value_type;
  int saved_value;
  SdsExpression *value_temporary;
  unsigned int pending_effects;
  unsigned int comma_tail;
  SdsExpression *operand_copy;
  int value_opcode;
  unsigned int *exit_block;
  int split_off_effects;

  split_off_effects = 0;
  if ( selector )
  {
    value_opcode = (char)selector->opcode;
    if ( (backend_opcode_class_flags[value_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 && is_simple_address(selector->value_or_left) )
    {
      operand_copy = (SdsExpression *)copy_expression_tree((unsigned int *)selector->value_or_left);
      append_expression(current_block, (int)selector);
      selector = operand_copy;
      value_opcode = (char)operand_copy->opcode;
    }
    if ( value_opcode == EXPR_COMMA_KEEP_OPERANDS || value_opcode == EXPR_COMMA )
    {
      pending_effects = selector->pending_effects;
      append_expression(current_block, selector->value_or_left);
      comma_tail = selector->high_word_or_right;
      if ( pending_effects )
      {
        if ( *(unsigned int *)(comma_tail + 16) )
          pending_effects = make_comma_expression(EXPR_COMMA, *(unsigned int *)(comma_tail + 16), pending_effects);
        *(unsigned int *)(comma_tail + 16) = pending_effects;
      }
      return (unsigned int *)bb_esw(switch_record, comma_tail);
    }
    if ( value_opcode == EXPR_CONDITIONAL || value_opcode == EXPR_CONDITIONAL_EFFECTS )
    {
      if ( selector->pending_effects )
        ccm_template_error(str_bb_esw_unexpected_side);
      return (unsigned int *)bb_esw_conditional(switch_record, selector, split_off_effects);
    }
    if ( remove_sides(&selector->type_header, &split_off_effects, 4, 0) )
      eval_en(selector);
    selector = (SdsExpression *)hoist_comma_effects(&current_block, selector, 4);
    if ( selector )
    {
      value_opcode = (char)selector->opcode;
      if ( value_opcode == EXPR_CONDITIONAL || value_opcode == EXPR_CONDITIONAL_EFFECTS )
        return (unsigned int *)bb_esw_conditional(switch_record, selector, split_off_effects);
    }
  }
  if ( split_off_effects )
  {
    copy_words8(&value_type, selector);
    value_temporary = (SdsExpression *)make_temporary(&value_type);
    temporary_copy = copy_expression_tree(value_temporary);
    saved_value = make_assignment(EXPR_ASSIGN, temporary_copy, selector);
    saved_with_effects = make_comma_expression(EXPR_COMMA, saved_value, split_off_effects);
    append_expression(current_block, saved_with_effects);
    selector = value_temporary;
  }
  if ( selector && (backend_opcode_class_flags[(char)selector->opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 && is_simple_address(selector->value_or_left) )
  {
    address_copy = (SdsExpression *)copy_expression_tree((unsigned int *)selector->value_or_left);
    append_expression(current_block, (int)selector);
    selector = address_copy;
  }
  exit_block = (unsigned int *)current_block;
  *(unsigned char *)(current_block + 36) = 5;
  branch_value = return_third(current_block, 0, (int)selector);
  exit_block[12] = branch_value;
  exit_block[13] = switch_record;
  exit_block[1] |= 8u;
  exit_result = exit_block;
  exit_block[10] = 0;
  return exit_result;
}
