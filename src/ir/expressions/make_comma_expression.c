/* Build the comma expression and preserve pending effects from both operands. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

int effects_of(int);
int make_node(char, int, int, int);

SdsExpression *make_comma_expression(int comma_opcode, void *left_operand, void *right_operand)
{
  SdsExpression *left = decay_operand(left_operand);
  SdsExpression *right = decay_operand(right_operand);
  unsigned int right_pending = 0;
  if (comma_opcode != EXPR_COMMA_KEEP_OPERANDS) {
    left = (SdsExpression *)effects_of((int)left);
    if (!left)
      return right;

    if (left->pending_effects) {
      SdsExpression *effects = (SdsExpression *)left->pending_effects;
      left->pending_effects = 0;
      left = make_comma_expression(EXPR_COMMA, left, effects);
    }
    right_pending = right->pending_effects;
    right->pending_effects = 0;
  }

  SdsTypeHeader right_type = right->type_header;
  SdsExpression *comma = (SdsExpression *)make_node(comma_opcode, (int)left, (int)right, (int)&right_type);
  comma->pending_effects = right_pending;
  return comma;
}
