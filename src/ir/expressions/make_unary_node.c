#include "expression_operands.h"
#include "record_copy.h"


SdsExpression *make_unary_node(unsigned char opcode, void *operand, const void *type_header)
{
  SdsExpression *node;

  node = allocate_expression();
  node->opcode = opcode;
  node->left_operand = operand;
  copy_type_header(&node->type_header, type_header);
  return node;
}
