#include "compiler_abi.h"
#include "record_copy.h"

SdsExpression **node_allocate(SdsExpression **output);
SdsExpression *make_typed_node(int opcode, SdsExpression *left, SdsExpression *right, unsigned int flags_or_third, SdsTypeHeader *result_type);

SdsExpression *make_typed_node(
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
  copy_type_header(typed_node, result_type);
  return output;
}
