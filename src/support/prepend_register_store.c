#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

SdsExpression *backend_copy_expression_node(const void *source);
SdsExpression *prepend_register_store(SdsExpression *node, SdsExpression *destination, unsigned int register_id)
{
  SdsExpression *original_expression = backend_copy_expression_node(node);
  SdsExpression *store = make_register_store(destination, register_id);
  node->opcode = EXPR_COMMA;
  node->left_operand = store;
  node->right_operand = original_expression;
  return original_expression;
}
