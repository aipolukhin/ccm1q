#include "expression_operands.h"
#include "record_copy.h"

SdsExpression *make_call_node(int opcode, SdsExpression *callee, SdsExpression *arguments,
                              unsigned int argument_stack_bytes, const SdsTypeHeader *result_type)
{
  SdsExpression *node = allocate_expression();

  node->opcode = opcode;
  node->argument_stack_bytes = argument_stack_bytes;
  if (opcode == EXPR_CALL_WITH_ARGUMENTS)
  {
    node->left_operand = arguments;
    node->right_operand = callee;
  }
  else
  {
    node->left_operand = callee;
    node->right_operand = 0;
  }
  copy_type_header(&node->type_header, result_type);
  return node;
}
