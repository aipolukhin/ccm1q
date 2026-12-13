/* Checks for a conditional lvalue with compatible value operands using the qualifier of the reference target. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *, unsigned int, unsigned int);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
int __cdecl cxx_conditional_binds_reference(const SdsExpression *expression, SdsTypeHeader *referent_type);

int __cdecl cxx_conditional_binds_reference(const SdsExpression *expression, SdsTypeHeader *referent_type)
{
  const int comparison_mode = ccm_qualifier_test(referent_type, 0x40, 1) ? 16 : 1;
  if ( expression->opcode != EXPR_CONDITIONAL )
    return 0;
  SdsExpression *true_operand = (SdsExpression *)expression->high_word_or_right;
  SdsExpression *false_operand = (SdsExpression *)expression->flags_or_third;
  return types_assignable((unsigned int *)true_operand, (unsigned int *)false_operand, comparison_mode)
      && cxx_find_indirection_operand(true_operand) && cxx_find_indirection_operand(false_operand);
}
