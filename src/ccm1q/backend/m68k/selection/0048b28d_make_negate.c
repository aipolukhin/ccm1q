/* 0048b28d make_negate (READ: unary token 4 (-); eval_en opcode 16) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 a1, unsigned int a2, _DWORD *a3) __asm__("FUN_0040b670");
extern _DWORD __cdecl negate_fp(unsigned int *, unsigned int *) __asm__("FUN_0048f954");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char str_op_negate[] __asm__("DAT_004b4fc4");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
SdsNodeCandidate *__cdecl make_negate(SdsNodeCandidate *operand) __asm__("FUN_0048b28d");

SdsNodeCandidate *__cdecl make_negate(SdsNodeCandidate *operand)
{
  SdsTypeHeaderCandidate promoted_type; // [esp+Ch] [ebp-Ch] BYREF
  SdsNodeCandidate *promoted_node; // [esp+14h] [ebp-4h]
  SdsNodeCandidate *decayed_operand; // [esp+20h] [ebp+8h]
  SdsNodeCandidate *promoted_operand; // [esp+20h] [ebp+8h]

  decayed_operand = (SdsNodeCandidate *)decay_operand(operand);
  promoted_node = decayed_operand;
  promoted_type.kind_qualifiers = arithmetic_conversion_code(&decayed_operand->type_header, &decayed_operand->type_header);
  if ( promoted_type.kind_qualifiers )
  {
    promoted_type.derivation_count = 0;
    promoted_operand = backend_convert_expression_type(decayed_operand, &promoted_type);
    promoted_node = promoted_operand;
    if ( promoted_operand->opcode != 8 || (promoted_node->flags_candidate & 8) != 0 )
    {
      return make_unary_node(0x10u, (unsigned int)promoted_operand, promoted_node);
    }
    else
    {
      if ( ccm_header_is_floating(&promoted_type) )
        negate_fp(&promoted_node->value_or_left_1c, &promoted_node->value_or_left_1c);
      else
        promoted_node->value_or_left_1c = -promoted_node->value_or_left_1c;
      normalize_constant(promoted_node);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_negate);
    return (SdsNodeCandidate *)make_int_constant(0);
  }
  return promoted_operand;
}
