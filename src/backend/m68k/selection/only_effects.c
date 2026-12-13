#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int __cdecl make_comma_expression(int, unsigned int, int);
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl ispvol(int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl make_node(char, int, int, int);
extern int __cdecl effects_of(int);
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_i_only_effects[];
int __cdecl only_effects(int effects_expression, unsigned int *pending_out);

int __cdecl only_effects(int effects_expression, unsigned int *pending_out)
{
  int pending_list;
  int third_effects;
  unsigned int *right_effects;
  int middle_effects;
  unsigned int right_type[2];
  int left_effects;
  int decayed_opcode;
  SdsExpression *expression = (SdsExpression *)effects_expression;
  SdsExpression *decayed_node;

  if ( !expression )
    return 0;
  pending_list = expression->pending_effects;
  if ( pending_list )
  {
    if ( *pending_out )
      *pending_out = make_comma_expression(EXPR_COMMA, *pending_out, pending_list);
    else
      *pending_out = pending_list;
    expression->pending_effects = 0;
  }
  decayed_node = (SdsExpression *)decay_operand((unsigned char *)expression);
  decayed_opcode = (char)decayed_node->opcode;
  if ( (backend_opcode_class_flags[decayed_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[decayed_opcode] & EXPR_CLASS_DIRECT_EFFECT) != 0
    || decayed_opcode == EXPR_INDIRECTION && ispvol(decayed_node->value_or_left)
    || decayed_opcode == EXPR_INLINE_CALL_RESULT
    || decayed_opcode == EXPR_DECREMENT_IN_PLACE
    || decayed_opcode == EXPR_INCREMENT_IN_PLACE
    || decayed_opcode == EXPR_PUSH_ARGUMENT )
  {
    return (int)decayed_node;
  }
  if ( (backend_opcode_class_flags[decayed_opcode] & EXPR_CLASS_UNARY) != 0 )
    return only_effects(decayed_node->value_or_left, pending_out);
  if ( (backend_opcode_class_flags[decayed_opcode] & EXPR_CLASS_BINARY) != 0 )
  {
    left_effects = only_effects(decayed_node->value_or_left, pending_out);
    right_effects = (unsigned int *)only_effects(decayed_node->high_word_or_right, pending_out);
    if ( left_effects )
    {
      if ( right_effects )
      {
        copy_words8(right_type, right_effects);
        return make_node(EXPR_COMMA, left_effects, (int)right_effects, (int)right_type);
      }
      else
      {
        return left_effects;
      }
    }
    else
    {
      return (int)right_effects;
    }
  }
  else if ( decayed_opcode == EXPR_CONDITIONAL || decayed_opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    middle_effects = effects_of(decayed_node->high_word_or_right);
    third_effects = effects_of(decayed_node->flags_or_third);
    if ( middle_effects || third_effects )
    {
      decayed_node->opcode = EXPR_CONDITIONAL_EFFECTS;
      decayed_node->high_word_or_right = middle_effects;
      decayed_node->flags_or_third = third_effects;
      return (int)decayed_node;
    }
    else
    {
      return only_effects(decayed_node->value_or_left, pending_out);
    }
  }
  else
  {
    return ccm1q_table_failure(str_i_only_effects, decayed_opcode);
  }
}
