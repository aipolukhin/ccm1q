/* Build the comma expression and preserve pending effects from both operands. */
#include "compiler_abi.h"
#include "compiler_operators.h"

unsigned char *decay_operand(unsigned char *);
int effects_of(int);
int copy_words8(unsigned int *, unsigned int *);
int make_node(char, int, int, int);

int make_comma_expression(int comma_opcode, unsigned char *left_operand, unsigned char *right_operand)
{
  SdsExpression *left = (SdsExpression *)decay_operand(left_operand);
  SdsExpression *right = (SdsExpression *)decay_operand(right_operand);
  unsigned int right_pending = 0;
  if (comma_opcode != EXPR_COMMA_KEEP_OPERANDS) {
    left = (SdsExpression *)effects_of((int)left);
    if (!left)
      return (int)right;

    if (left->pending_effects) {
      unsigned char *effects = (unsigned char *)left->pending_effects;
      left->pending_effects = 0;
      left = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)left, effects);
    }
    right_pending = right->pending_effects;
    right->pending_effects = 0;
  }

  SdsTypeHeader right_type;
  copy_words8((unsigned int *)&right_type, (unsigned int *)&right->type_header);
  SdsExpression *comma = (SdsExpression *)make_node(comma_opcode, (int)left, (int)right, (int)&right_type);
  comma->pending_effects = right_pending;
  return (int)comma;
}
