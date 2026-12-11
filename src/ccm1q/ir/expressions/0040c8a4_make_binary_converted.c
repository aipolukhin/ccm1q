/* 0040c8a4 make_binary_converted (READ: both operands decay_operand, converted to their arithmetic_conversion_code, make_binary_folded) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_binary_folded(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040c91a");
SdsNodeCandidate *__cdecl make_binary_converted(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040c8a4");

SdsNodeCandidate *__cdecl make_binary_converted(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second)
{
  SdsNodeCandidate *converted_first; // [esp-8h] [ebp-1Ch]
  SdsNodeCandidate *converted_second; // [esp-4h] [ebp-18h]
  SdsTypeHeaderCandidate target_type; // [esp+Ch] [ebp-8h] BYREF
  SdsNodeCandidate *decayed_first; // [esp+20h] [ebp+Ch]
  SdsNodeCandidate *decayed_second; // [esp+24h] [ebp+10h]

  decayed_first = (SdsNodeCandidate *)decay_operand(first);
  decayed_second = (SdsNodeCandidate *)decay_operand(second);
  target_type.kind_qualifiers = arithmetic_conversion_code(&decayed_first->type_header, &decayed_second->type_header);
  target_type.derivation_count = 0;
  converted_second = backend_convert_expression_type(decayed_second, &target_type);
  converted_first = backend_convert_expression_type(decayed_first, &target_type);
  return make_binary_folded(opcode, converted_first, converted_second);
}
