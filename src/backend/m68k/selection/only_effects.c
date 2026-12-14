#include "compiler_abi.h"
#include "type_queries.h"
#include "expression_operands.h"

int ccm1q_table_failure(char *format, int opcode);
extern char str_i_only_effects[];

SdsExpression *only_effects(SdsExpression *expression, SdsExpression **pending)
{
  SdsExpression *node;
  int opcode;
  unsigned int classes;

  if (!expression)
    return 0;
  if (expression->effects_before_value)
  {
    SdsExpression *before = expression->effects_before_value;
    *pending = *pending ? make_comma_expression(EXPR_COMMA, *pending, before) : before;
    expression->effects_before_value = 0;
  }

  node = decay_operand(expression);
  opcode = (signed char)node->opcode;
  classes = backend_opcode_class_flags[opcode];
  if (classes & EXPR_CLASS_LEAF)
    return 0;
  if ((classes & EXPR_CLASS_DIRECT_EFFECT) ||
      (opcode == EXPR_INDIRECTION && pointer_access_is_volatile(&node->left_operand->type_header)) ||
      opcode == EXPR_INLINE_CALL_RESULT || opcode == EXPR_DECREMENT_IN_PLACE ||
      opcode == EXPR_INCREMENT_IN_PLACE || opcode == EXPR_PUSH_ARGUMENT)
    return node;

  if (classes & EXPR_CLASS_UNARY)
    return only_effects(node->left_operand, pending);
  if (classes & EXPR_CLASS_BINARY)
  {
    SdsExpression *left = only_effects(node->left_operand, pending);
    SdsExpression *right = only_effects(node->right_operand, pending);
    if (left && right)
    {
      SdsTypeHeader type = right->type_header;
      return make_binary_node(EXPR_COMMA, left, right, &type);
    }
    return left ? left : right;
  }
  if (opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS)
  {
    SdsExpression *then_effects = effects_of(node->right_operand);
    SdsExpression *else_effects = effects_of(node->third_operand);
    if (!then_effects && !else_effects)
      return only_effects(node->left_operand, pending);

    node->opcode = EXPR_CONDITIONAL_EFFECTS;
    node->right_operand = then_effects;
    node->third_operand = else_effects;
    return node;
  }

  return (SdsExpression *)ccm1q_table_failure(str_i_only_effects, opcode);
}
