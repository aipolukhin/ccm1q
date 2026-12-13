/* Checks for a conditional node with assignment-compatible value operands that both contain an indirection. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
int __cdecl cxx_is_class_conditional(const SdsExpression *expression);

int __cdecl cxx_is_class_conditional(const SdsExpression *expression)
{
  if ( expression->opcode != EXPR_CONDITIONAL )
    return 0;
  SdsExpression *true_operand = (SdsExpression *)expression->high_word_or_right;
  SdsExpression *false_operand = (SdsExpression *)expression->flags_or_third;
  return types_assignable((unsigned int *)true_operand, (unsigned int *)false_operand, 1)
      && cxx_find_indirection_operand(true_operand)
      && cxx_find_indirection_operand(false_operand);
}
