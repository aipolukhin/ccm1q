/* 0042be30 cxx_conditional_binds_reference (READ: IDA. Checks for a conditional lvalue with compatible value operands using the qualifier of the reference target.) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *, unsigned int, unsigned int) __asm__("FUN_00485dc3");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
int __cdecl cxx_conditional_binds_reference(const SdsNodeCandidate *expression, SdsTypeHeaderCandidate *referent_type) __asm__("FUN_0042be30");

int __cdecl cxx_conditional_binds_reference(const SdsNodeCandidate *expression, SdsTypeHeaderCandidate *referent_type)
{
  const int comparison_mode = ccm_qualifier_test(referent_type, 0x40, 1) ? 16 : 1;
  if ( expression->opcode != 96 )
    return 0;
  SdsNodeCandidate *true_operand = (SdsNodeCandidate *)expression->value_hi_or_right_20;
  SdsNodeCandidate *false_operand = (SdsNodeCandidate *)expression->flags_or_third_24;
  return types_assignable((_DWORD *)true_operand, (_DWORD *)false_operand, comparison_mode)
      && cxx_find_indirection_operand(true_operand) && cxx_find_indirection_operand(false_operand);
}
