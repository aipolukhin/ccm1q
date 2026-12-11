/* 0048b447 make_complement (READ: unary token 41 (~); eval_en opcode 17) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 a1, unsigned int a2, _DWORD *a3) __asm__("FUN_0040b670");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char ccm1q_ref_004b4fcc[] __asm__("DAT_004b4fcc");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
SdsNodeCandidate *__cdecl make_complement(SdsNodeCandidate *node) __asm__("FUN_0048b447");

SdsNodeCandidate *__cdecl make_complement(SdsNodeCandidate *node)
{
  SdsTypeHeaderCandidate complement_type; // [esp+Ch] [ebp-Ch] BYREF
  SdsTypeHeaderCandidate *operand_type; // [esp+14h] [ebp-4h]
  SdsNodeCandidate *decayed_operand; // [esp+20h] [ebp+8h]
  SdsNodeCandidate *converted_operand; // [esp+20h] [ebp+8h]

  decayed_operand = (SdsNodeCandidate *)decay_operand(node);
  operand_type = &decayed_operand->type_header;
  complement_type.kind_qualifiers = arithmetic_conversion_code(&decayed_operand->type_header, &decayed_operand->type_header);
  if ( complement_type.kind_qualifiers && ccm_header_is_integer(operand_type) )
  {
    complement_type.derivation_count = 0;
    converted_operand = backend_convert_expression_type(decayed_operand, &complement_type);
    operand_type = &converted_operand->type_header;
    if ( converted_operand->opcode != 8 || (*(_WORD *)&operand_type[1].kind_qualifiers & 8) != 0 )
    {
      return make_unary_node(0x11u, (unsigned int)converted_operand, operand_type);
    }
    else
    {
      operand_type[3].derivation_table = (SdsDerivationEntryCandidate *)~(int)operand_type[3].derivation_table;
      normalize_constant((SdsNodeCandidate *)operand_type);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)ccm1q_ref_004b4fcc);
    return (SdsNodeCandidate *)make_int_constant(0);
  }
  return converted_operand;
}
