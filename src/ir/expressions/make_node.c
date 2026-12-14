#include "compiler_abi.h"
#include "record_copy.h"

SdsExpression **node_allocate(SdsExpression **output);
int make_node(char opcode, int left_word, int right_word, int result_type)
{
  SdsExpression *allocated_node;
  SdsExpression *node;

  node_allocate(&allocated_node);
  node = allocated_node;
  allocated_node->opcode = opcode;
  node->value_or_left = left_word;
  node->high_word_or_right = right_word;
  node->flags_or_third = 0;
  copy_type_header(&node->type_header, (const void *)result_type);
  return (int)allocated_node;
}
