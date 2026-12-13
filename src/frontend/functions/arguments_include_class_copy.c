#include "compiler_abi.h"
#include "compiler_operators.h"
int __cdecl arguments_include_class_copy(int expression_address);

int __cdecl arguments_include_class_copy(int expression_address)
{
  const SdsExpression *expression = (const SdsExpression *)expression_address;
  int right_flagged;

  if ( expression->opcode != EXPR_COMMA_KEEP_OPERANDS )
    return expression->opcode == EXPR_PUSH_ARGUMENT && (expression->flags & EXPR_ARGUMENT_CLASS_COPY) != 0;
  right_flagged = arguments_include_class_copy(expression->high_word_or_right);
  return arguments_include_class_copy(expression->value_or_left) | right_flagged;
}
