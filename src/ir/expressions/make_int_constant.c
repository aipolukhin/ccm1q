#include "expression_operands.h"

SdsExpression *make_int_constant(int value)
{
  SdsExpression *node = allocate_expression();

  node->opcode = EXPR_CONSTANT;
  node->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
  node->type_header.derivation_count = 0;
  node->constant_word = (unsigned int)value;
  return node;
}
