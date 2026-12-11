/* 0044fabb test_bit_field (READ: an opcode 34 node on a bit field becomes !!(field & (mask << shift)) in the container kind, crunched) */
#include "ccm1q_raw.h"
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern SdsNodeCandidate *__cdecl ccm1q_construct_83_85(int opcode, SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *a3) __asm__("FUN_0040d0f4");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl make_logical_not(_BYTE *) __asm__("FUN_0048b62d");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern int __cdecl crunch(ccm1q_node_candidate *node, SdsRuleCandidate *rule, int a3, int *a4, int a5, int *a6) __asm__("FUN_00421eaf");
int __cdecl test_bit_field(int test_node, int crunch_flags) __asm__("FUN_0044fabb");

int __cdecl test_bit_field(int test_node, int crunch_flags)
{
  int container_bits; // ebx
  SdsTypeHeaderCandidate *mask_constant; // eax
  SdsNodeCandidate *masked; // eax
  _BYTE *not_masked; // eax
  int field_bits; // [esp+Ch] [ebp-1Ch]
  SdsTypeHeaderCandidate *field_operand; // [esp+10h] [ebp-18h]
  SdsTypeHeaderCandidate container_type; // [esp+14h] [ebp-14h] BYREF
  SdsTypeHeaderCandidate *field_view; // [esp+1Ch] [ebp-Ch]
  int field_shift; // [esp+20h] [ebp-8h]
  SdsNodeCandidate *truth_value; // [esp+24h] [ebp-4h]

  field_view = (SdsTypeHeaderCandidate *)test_node;
  if ( *(_BYTE *)(test_node + 10) != 34 )
    return 0;
  field_operand = (SdsTypeHeaderCandidate *)field_view[3].derivation_table;
  field_view = field_operand;
  if ( !header_is_bit_field(field_operand) )
    return 0;
  field_bits = backend_type_size_bytes(field_view);
  container_type.kind_qualifiers = bit_field_kind_code(field_view);
  container_type.derivation_count = 0;
  container_bits = 8 * ccm_type_widths[container_type.kind_qualifiers & 0xF];
  field_shift = container_bits - (field_bits + (unsigned __int8)(ccm_header_mode_word(field_view) >> 16));
  copy_words8(field_operand, &container_type);
  mask_constant = (SdsTypeHeaderCandidate *)make_typed_constant(low_bit_masks[field_bits] << field_shift, &container_type);
  masked = ccm1q_construct_83_85(83, field_operand, mask_constant);
  truth_value = backend_convert_expression_type(masked, &container_type);
  not_masked = (_BYTE *)make_logical_not(truth_value);
  truth_value = (SdsNodeCandidate *)make_logical_not(not_masked);
  copy_words8(&container_type, (_DWORD *)test_node);
  copy_words48((ccm1q_node_candidate *)test_node, (const ccm1q_node_candidate *)truth_value);
  copy_words8((_DWORD *)test_node, &container_type);
  crunch((ccm1q_node_candidate *)test_node, nullptr, crunch_flags, nullptr, 0, nullptr);
  return 1;
}
