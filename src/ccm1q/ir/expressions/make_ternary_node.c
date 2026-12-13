#include "compiler_abi.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern unsigned int __cdecl copy_words8(unsigned int *, int);
int __cdecl make_ternary_node(char opcode, int left_word, int right_word, int third_word, int result_type);

int __cdecl make_ternary_node(char opcode, int left_word, int right_word, int third_word, int result_type)
{
  SdsExpression *allocated_node;
  SdsExpression *node;

  node_allocate(&allocated_node);
  node = allocated_node;
  allocated_node->opcode = opcode;
  node->value_or_left = left_word;
  node->high_word_or_right = right_word;
  node->flags_or_third = third_word;
  copy_words8((unsigned int *)&node->type_header, result_type);
  return (int)allocated_node;
}
