/* 0048b39e make_unary_plus (READ: unary prefix token 3 (+)) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char str_op_unary_plus[] __asm__("DAT_004b4fc8");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
SdsNodeCandidate *__cdecl make_unary_plus(SdsNodeCandidate *node) __asm__("FUN_0048b39e");

SdsNodeCandidate *__cdecl make_unary_plus(SdsNodeCandidate *node)
{
  SdsTypeHeaderCandidate target_type; // [esp+Ch] [ebp-Ch] BYREF
  SdsTypeHeaderCandidate *type_header; // [esp+14h] [ebp-4h]
  SdsNodeCandidate *decayed_node; // [esp+20h] [ebp+8h]

  decayed_node = decay_operand(node);
  type_header = &decayed_node->type_header;
  target_type.kind_qualifiers = arithmetic_conversion_code(&decayed_node->type_header, &decayed_node->type_header);
  if ( target_type.kind_qualifiers )
  {
    target_type.derivation_count = 0;
    return backend_convert_expression_type(decayed_node, &target_type);
  }
  else if ( !opt_50_dialect || !header_is_pointer(type_header) )
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_unary_plus);
    return make_int_constant(0);
  }
  return decayed_node;
}
