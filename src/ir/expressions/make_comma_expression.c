/* Build the comma expression and preserve pending effects from both operands. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"


SdsExpression *make_comma_expression(int comma_opcode, void *left_operand, void *right_operand)
{
  SdsExpression *left = decay_operand(left_operand);
  SdsExpression *right = decay_operand(right_operand);
  SdsExpression *right_pending = 0;
  if (comma_opcode != EXPR_COMMA_KEEP_OPERANDS) {
    left = effects_of(left);
    if (!left)
      return right;

    if (left->effects_before_value) {
      SdsExpression *effects = left->effects_before_value;
      left->effects_before_value = 0;
      left = make_comma_expression(EXPR_COMMA, left, effects);
    }
    right_pending = right->effects_before_value;
    right->effects_before_value = 0;
  }

  SdsTypeHeader right_type = right->type_header;
  SdsExpression *comma = make_binary_node(comma_opcode, left, right, &right_type);
  comma->effects_before_value = right_pending;
  return comma;
}
