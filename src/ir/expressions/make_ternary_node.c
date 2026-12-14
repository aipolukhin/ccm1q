#include "expression_operands.h"
#include "record_copy.h"


SdsExpression *make_ternary_node(unsigned char opcode, void *test, void *then_value, void *else_value,
                                 const void *type_header)
{
  SdsExpression *node;
  node = allocate_expression();
  node->opcode = opcode;
  node->left_operand = test;
  node->right_operand = then_value;
  node->third_operand = else_value;
  copy_type_header(&node->type_header, type_header);
  return node;
}
