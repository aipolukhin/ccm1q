/* 0044fc0f assign_bit_field (READ: an integer or pointer assignment (51) to a bit field (or from a cast of one) rewritten with masks and shifts: field = (field & ~(mask << shift)) | ((value & mask) << shift), or the read (field >> shift) & width) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl ccm1q_construct_83_85(int opcode, SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *a3) __asm__("FUN_0040d0f4");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern SdsTypeHeaderCandidate shift_count_type __asm__("DAT_004b4b50");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8 a1, unsigned int a2, unsigned int a3, _DWORD *a4) __asm__("FUN_0040b6ba");
extern SdsNodeCandidate *__cdecl ccm1q_construct_81_82(int a1, SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *a3) __asm__("FUN_0040d1b4");
extern int __cdecl crunch(ccm1q_node_candidate *node, SdsRuleCandidate *rule, int a3, int *a4, int a5, int *a6) __asm__("FUN_00421eaf");
extern SdsNodeCandidate *__cdecl make_assignment(int a1, _BYTE *a2, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
int __cdecl assign_bit_field(int assign_node) __asm__("FUN_0044fc0f");

int __cdecl assign_bit_field(int assign_node)
{
  int kind_code; // eax
  int container_bits; // ebx
  SdsTypeHeaderCandidate *mask_constant; // eax
  SdsNodeCandidate *masked_value; // eax
  SdsTypeHeaderCandidate *shift_constant; // eax
  SdsNodeCandidate *shifted_constant; // eax
  SdsNodeCandidate *shift_count; // eax
  SdsNodeCandidate *shift_count_converted; // eax
  SdsNodeCandidate *clear_mask_constant; // eax
  SdsNodeCandidate *clear_mask; // eax
  SdsNodeCandidate *extract_shift_count; // eax
  SdsNodeCandidate *extract_shift_converted; // eax
  unsigned int field_width_constant; // eax
  int field_bits; // [esp+Ch] [ebp-34h]
  SdsTypeHeaderCandidate *destination_field; // [esp+10h] [ebp-30h]
  SdsNodeCandidate *merged_assignment; // [esp+10h] [ebp-30h]
  SdsTypeHeaderCandidate *source_field; // [esp+14h] [ebp-2Ch]
  SdsNodeCandidate *extract_node; // [esp+14h] [ebp-2Ch]
  SdsTypeHeaderCandidate target_type; // [esp+18h] [ebp-28h] BYREF
  int container_kind; // [esp+20h] [ebp-20h]
  SdsTypeHeaderCandidate *node_view; // [esp+24h] [ebp-1Ch]
  int field_shift; // [esp+28h] [ebp-18h]
  BOOL needs_clear; // [esp+2Ch] [ebp-14h]
  int assign_opcode; // [esp+30h] [ebp-10h]
  SdsNodeCandidate *assigned_value; // [esp+34h] [ebp-Ch]
  int field_mask; // [esp+38h] [ebp-8h]
  SdsTypeHeaderCandidate *field_view; // [esp+3Ch] [ebp-4h]

  node_view = (SdsTypeHeaderCandidate *)assign_node;
  assign_opcode = *(char *)(assign_node + 10);
  if ( assign_opcode != 51 || !ccm_header_is_integer(node_view) && !header_is_pointer(node_view) )
    return 0;
  destination_field = (SdsTypeHeaderCandidate *)node_view[3].derivation_table;
  assigned_value = *(SdsNodeCandidate **)&node_view[4].kind_qualifiers;
  field_view = destination_field;
  if ( LOBYTE(destination_field[1].derivation_index) == 19 && header_is_bit_field(field_view) )
  {
    source_field = destination_field;
  }
  else
  {
    field_view = &assigned_value->type_header;
    if ( assigned_value->opcode != 25 )
      return 0;
    source_field = (SdsTypeHeaderCandidate *)field_view[3].derivation_table;
    field_view = source_field;
    if ( LOBYTE(source_field[1].derivation_index) != 19 || !header_is_bit_field(field_view) )
      return 0;
  }
  field_bits = backend_type_size_bytes(field_view);
  LOBYTE(kind_code) = bit_field_kind_code(field_view);
  container_kind = kind_code;
  container_bits = 8 * ccm_type_widths[kind_code & 0xF];
  field_shift = container_bits - (field_bits + (unsigned __int8)(ccm_header_mode_word(field_view) >> 16));
  field_view->kind_qualifiers = container_kind;
  if ( destination_field == source_field )
  {
    target_type.kind_qualifiers = container_kind;
    target_type.derivation_count = 0;
    field_mask = low_bit_masks[field_bits];
    needs_clear = 1;
    node_view = &assigned_value->type_header;
    if ( assigned_value->opcode == 8 && (*(_WORD *)&node_view[1].kind_qualifiers & 8) == 0 )
      needs_clear = (field_mask & (int)node_view[3].derivation_table) != field_mask;
    mask_constant = (SdsTypeHeaderCandidate *)make_typed_constant(field_mask, &target_type);
    masked_value = ccm1q_construct_83_85(83, &assigned_value->type_header, mask_constant);
    assigned_value = backend_convert_expression_type(masked_value, &target_type);
    node_view = &assigned_value->type_header;
    if ( assigned_value->opcode != 8 || (*(_WORD *)&node_view[1].kind_qualifiers & 8) != 0 )
    {
      if ( field_shift )
      {
        shift_count = (SdsNodeCandidate *)make_int_constant(field_shift);
        shift_count_converted = backend_convert_expression_type(shift_count, &shift_count_type);
        assigned_value = make_node(0x52u, (unsigned int)assigned_value, (unsigned int)shift_count_converted, &target_type);
      }
    }
    else
    {
      shift_constant = (SdsTypeHeaderCandidate *)make_int_constant(field_shift);
      shifted_constant = ccm1q_construct_81_82(82, &assigned_value->type_header, shift_constant);
      assigned_value = backend_convert_expression_type(shifted_constant, &target_type);
    }
    if ( needs_clear )
    {
      clear_mask_constant = (SdsNodeCandidate *)make_typed_constant(~(field_mask << field_shift), &target_type);
      clear_mask = backend_convert_expression_type(clear_mask_constant, &target_type);
      destination_field = (SdsTypeHeaderCandidate *)make_node(
                                                     0x45u,
                                                     (unsigned int)destination_field,
                                                     (unsigned int)clear_mask,
                                                     &target_type);
    }
    node_view = (SdsTypeHeaderCandidate *)assign_node;
    *(_DWORD *)(assign_node + 28) = destination_field;
    *(_DWORD *)&node_view[4].kind_qualifiers = assigned_value;
    crunch((ccm1q_node_candidate *)assigned_value, nullptr, 0, nullptr, 0, nullptr);
    crunch((ccm1q_node_candidate *)destination_field, nullptr, 16, nullptr, 0, nullptr);
    merged_assignment = make_assignment(71, destination_field, assigned_value);
    copy_words8(&target_type, (_DWORD *)assign_node);
    node_view = (SdsTypeHeaderCandidate *)assign_node;
    copy_words48((ccm1q_node_candidate *)assign_node, (const ccm1q_node_candidate *)merged_assignment);
    crunch((ccm1q_node_candidate *)assign_node, nullptr, 16, nullptr, 0, nullptr);
    copy_words8((_DWORD *)assign_node, &target_type);
  }
  else
  {
    target_type.kind_qualifiers = container_kind;
    target_type.derivation_count = 0;
    if ( field_shift )
    {
      extract_shift_count = (SdsNodeCandidate *)make_int_constant(field_shift);
      extract_shift_converted = backend_convert_expression_type(extract_shift_count, &shift_count_type);
      source_field = (SdsTypeHeaderCandidate *)make_node(0x51u, (unsigned int)source_field, (unsigned int)extract_shift_converted, &target_type);
    }
    copy_words8(&target_type, source_field);
    field_width_constant = make_int_constant(field_bits);
    extract_node = make_node(0x39u, (unsigned int)source_field, field_width_constant, &target_type);
    assigned_value->value_or_left_1c = (unsigned int)extract_node;
    crunch((ccm1q_node_candidate *)assign_node, nullptr, 16, nullptr, 0, nullptr);
  }
  return 1;
}
