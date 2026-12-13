#include "compiler_abi.h"
#include "compiler_operators.h"
extern void *__cdecl backend_copy_expression_node(const void *);
unsigned short *__cdecl copy_expression_tree(unsigned int *expression);

unsigned short *__cdecl copy_expression_tree(unsigned int *expression)
{
  const SdsExpression *original = (const SdsExpression *)expression;
  SdsExpression *copy;
  int opcode;

  if ( !expression )
    return 0;
  copy = backend_copy_expression_node(expression);
  copy->flags &= ~EXPR_CLEAR_ON_REWRITE;
  copy->pending_effects = (unsigned int)copy_expression_tree((unsigned int *)original->pending_effects);
  opcode = (signed char)copy->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
  {
    copy->value_or_left = (unsigned int)copy_expression_tree((unsigned int *)original->value_or_left);
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
    {
      copy->high_word_or_right = (unsigned int)copy_expression_tree((unsigned int *)original->high_word_or_right);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
        copy->flags_or_third = (unsigned int)copy_expression_tree((unsigned int *)original->flags_or_third);
    }
  }
  return (unsigned short *)copy;
}
