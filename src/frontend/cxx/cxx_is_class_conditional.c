/* Checks for a conditional node with assignment-compatible value operands that both contain an indirection. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "compiler_operators.h"

SdsExpression *cxx_find_indirection_operand(const SdsExpression *);
int cxx_is_class_conditional(const SdsExpression *expression)
{
  if ( expression->opcode != EXPR_CONDITIONAL )
    return 0;
  SdsExpression *true_operand = expression->right_operand;
  SdsExpression *false_operand = expression->third_operand;
  return types_assignable((unsigned int *)true_operand, (unsigned int *)false_operand, 1)
      && cxx_find_indirection_operand(true_operand)
      && cxx_find_indirection_operand(false_operand);
}
