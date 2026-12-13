#include "compiler_abi.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
SdsExpression *__cdecl make_typed_node(int opcode, SdsExpression *left, SdsExpression *right, unsigned int flags_or_third, SdsTypeHeader *result_type);

SdsExpression *__cdecl make_typed_node(
        int opcode,
        SdsExpression *left,
        SdsExpression *right,
        unsigned int flags_or_third,
        SdsTypeHeader *result_type)
{
  SdsExpression *output;
  SdsExpression *typed_node;

  node_allocate(&output);
  typed_node = output;
  output->opcode = opcode;
  typed_node->value_or_left = (unsigned int)left;
  typed_node->high_word_or_right = (unsigned int)right;
  typed_node->flags_or_third = flags_or_third;
  copy_words8(typed_node, result_type);
  return output;
}
