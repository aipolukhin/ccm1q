#include "compiler_abi.h"
#include "record_copy.h"

SdsExpression **node_allocate(SdsExpression **output);
SdsExpression *make_unary_node(unsigned char opcode, unsigned int operand_word, unsigned int *result_type)
{
  SdsExpression *output;
  SdsExpression *unary_node;

  node_allocate(&output);
  unary_node = output;
  output->opcode = opcode;
  unary_node->value_or_left = operand_word;
  copy_type_header(unary_node, result_type);
  return output;
}
