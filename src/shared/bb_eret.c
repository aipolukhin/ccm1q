#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsAction *__cdecl add_statement_expression(int);
extern int current_block;
extern int __cdecl return_third(int, int, int);
extern SdsAction *__cdecl append_expression(int, int);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl eval_en(ccm1q_expression_view *destination);
extern int __cdecl remove_sides(SdsTypeHeader *, SdsExpression **, int, int);
extern int __cdecl hoist_comma_effects(int *, int, int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_eret_unexpected_side[];
extern int __cdecl bb_ebcc(ccm1q_expression_view *);
extern int bb_beg();
extern void __cdecl set_jump_target(int, int);
int __cdecl bb_eret(SdsExpression *return_value);

int __cdecl bb_eret(SdsExpression *return_value)
{
  SdsExpression *temporary_copy;
  SdsExpression *value_temporary;
  int false_jump;
  SdsExpression *pending_effects;
  unsigned int comma_tail;
  int value_opcode;
  int return_block;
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
      return_block = current_block;
      *(unsigned char *)(current_block + 36) = 4;
      *(unsigned int *)(return_block + 48) = return_third(current_block, 0, (int)value_temporary);
    }
    else
    {
      return_block = current_block;
      *(unsigned char *)(current_block + 36) = 4;
      *(unsigned int *)(return_block + 48) = return_third(current_block, 0, (int)return_value);
    }
    *(unsigned int *)(return_block + 4) |= 8u;
    return return_block;
  }
  value_opcode = (char)return_value->opcode;
  if ( value_opcode == EXPR_COMMA_KEEP_OPERANDS || value_opcode == EXPR_COMMA )
  {
    pending_effects = (SdsExpression *)return_value->pending_effects;
    append_expression(current_block, return_value->value_or_left);
    comma_tail = return_value->high_word_or_right;
    if ( pending_effects )
    {
      if ( *(unsigned int *)(comma_tail + 16) )
        pending_effects = make_comma_expression(EXPR_COMMA, *(SdsExpression **)(comma_tail + 16), pending_effects);
      *(unsigned int *)(comma_tail + 16) = pending_effects;
    }
    return bb_eret((SdsExpression *)comma_tail);
  }
  if ( value_opcode != EXPR_CONDITIONAL && value_opcode != EXPR_CONDITIONAL_EFFECTS )
  {
    if ( remove_sides(&return_value->type_header, &split_off_effects, 4, 0) )
      eval_en((ccm1q_expression_view *)return_value);
    return_value = (SdsExpression *)hoist_comma_effects(&current_block, (int)return_value, 4);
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
