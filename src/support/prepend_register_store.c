#include "compiler_abi.h"
#include "compiler_operators.h"

extern SdsExpression *__cdecl backend_copy_expression_node(const void *source);
extern int __cdecl ccm_make_register_store(int destination, int register_id);
SdsExpression *__cdecl prepend_register_store(SdsExpression *node, SdsExpression *destination, unsigned int register_id);

SdsExpression *__cdecl prepend_register_store(SdsExpression *node, SdsExpression *destination, unsigned int register_id)
{
  SdsExpression *original_expression = backend_copy_expression_node(node);
  int store = ccm_make_register_store((int)destination, register_id);
  node->opcode = EXPR_COMMA;
  node->value_or_left = store;
  node->high_word_or_right = (unsigned int)original_expression;
  return original_expression;
}
