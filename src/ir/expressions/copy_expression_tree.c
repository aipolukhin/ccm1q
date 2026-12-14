#include "expression_operands.h"

SdsExpression *backend_copy_expression_node(const void *source);

SdsExpression *copy_expression_tree(const void *source)
{
  const SdsExpression *original = source;
  if (!original)
    return 0;

  SdsExpression *copy = backend_copy_expression_node(original);
  copy->flags &= ~EXPR_CLEAR_ON_REWRITE;
  copy->effects_before_value = copy_expression_tree(original->effects_before_value);
  unsigned int flags = backend_opcode_class_flags[(signed char)copy->opcode];
  if (!(flags & EXPR_CLASS_LEAF)) {
    copy->left_operand = copy_expression_tree(original->left_operand);
    if (!(flags & EXPR_CLASS_UNARY)) {
      copy->right_operand = copy_expression_tree(original->right_operand);
      if (!(flags & EXPR_CLASS_BINARY))
        copy->third_operand = copy_expression_tree(original->third_operand);
    }
  }
  return copy;
}
