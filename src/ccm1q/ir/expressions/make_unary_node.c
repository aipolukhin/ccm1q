#include "compiler_abi.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
SdsExpression *__cdecl make_unary_node(unsigned char opcode, unsigned int operand_word, unsigned int *result_type);

SdsExpression *__cdecl make_unary_node(unsigned char opcode, unsigned int operand_word, unsigned int *result_type)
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
