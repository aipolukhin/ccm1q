#include "compiler_abi.h"
extern SdsExpression **node_allocate(SdsExpression **output);
extern int copy_words8(unsigned int *, unsigned int *);
SdsExpression *make_unary_node(unsigned char opcode, unsigned int operand_word, unsigned int *result_type)
{
  SdsExpression *output;
  SdsExpression *unary_node;

  node_allocate(&output);
  unary_node = output;
  output->opcode = opcode;
  unary_node->value_or_left = operand_word;
  copy_words8(unary_node, result_type);
  return output;
}
