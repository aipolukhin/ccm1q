#include "expression_operands.h"
#include "record_copy.h"

SdsExpression **node_allocate(SdsExpression **output);

SdsExpression *make_binary_node(unsigned char opcode, void *left, void *right, const void *type_header)
{
  SdsExpression *node;
  node_allocate(&node);
  node->opcode = opcode;
  node->left_operand = left;
  node->right_operand = right;
  node->third_operand = 0;
  copy_type_header(&node->type_header, type_header);
  return node;
}
