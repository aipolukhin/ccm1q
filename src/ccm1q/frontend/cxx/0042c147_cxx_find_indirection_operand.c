/* 0042c147 cxx_find_indirection_operand (READ: IDA. Follows the right operand of a comma or the left operand of a flagged unary node to the first indirection, then returns its operand.) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *expression) __asm__("FUN_0042c147");

SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *expression)
{
  const int opcode = (signed char)expression->opcode;
  if ( opcode == 49 )
    return cxx_find_indirection_operand((const SdsNodeCandidate *)expression->value_hi_or_right_20);
  if ( (backend_opcode_class_flags[opcode] & 4) != 0 || opcode == 28 || opcode == 29 || opcode == 30 )
    return cxx_find_indirection_operand((const SdsNodeCandidate *)expression->value_or_left_1c);
  if ( opcode == 19 )
    return (SdsNodeCandidate *)expression->value_or_left_1c;
  return nullptr;
}
