#include "compiler_abi.h"
#include "record_copy.h"

SdsExpression **node_allocate(SdsExpression **output);
int make_ternary_node(char opcode, int left_word, int right_word, int third_word, int result_type)
{
  SdsExpression *allocated_node;
  SdsExpression *node;

  node_allocate(&allocated_node);
  node = allocated_node;
  allocated_node->opcode = opcode;
  node->value_or_left = left_word;
  node->high_word_or_right = right_word;
  node->flags_or_third = third_word;
  copy_type_header(&node->type_header, (const void *)result_type);
  return (int)allocated_node;
}
