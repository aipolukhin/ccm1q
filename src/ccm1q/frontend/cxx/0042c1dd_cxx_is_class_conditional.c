/* 0042c1dd cxx_is_class_conditional (READ: IDA. Checks for a conditional node with assignment-compatible value operands that both contain an indirection.) */
#include "ccm1q_raw.h"
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
int __cdecl cxx_is_class_conditional(const SdsNodeCandidate *expression) __asm__("FUN_0042c1dd");

int __cdecl cxx_is_class_conditional(const SdsNodeCandidate *expression)
{
  if ( expression->opcode != 96 )
    return 0;
  SdsNodeCandidate *true_operand = (SdsNodeCandidate *)expression->value_hi_or_right_20;
  SdsNodeCandidate *false_operand = (SdsNodeCandidate *)expression->flags_or_third_24;
  return types_assignable((_DWORD *)true_operand, (_DWORD *)false_operand, 1)
      && cxx_find_indirection_operand(true_operand)
      && cxx_find_indirection_operand(false_operand);
}
