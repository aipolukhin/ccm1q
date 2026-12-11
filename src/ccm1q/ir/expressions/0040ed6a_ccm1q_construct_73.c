/* 0040ed6a. Build subtraction. A difference between pointers is expressed in elements. */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested) __asm__("FUN_0041fe5a");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");
extern SdsTypeHeaderCandidate *pointer_difference_type __asm__("DAT_004bdb04");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern int __cdecl ccm1q_construct_75(SdsNodeCandidate *node, SdsNodeCandidate *a2, int a3) __asm__("FUN_0040e7e7");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_subtract_pointers_to_diff[] __asm__("s_cannot_subtract_pointers_to_diff_004a1d48");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern _DWORD __cdecl types_assignable(SdsNodeCandidate *, SdsTypeHeaderCandidate *, _DWORD) __asm__("FUN_004871ea");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern _DWORD __cdecl make_negate(SdsNodeCandidate *node) __asm__("FUN_0048b28d");
extern SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char str_op_sub[] __asm__("DAT_004a1d74");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
SdsNodeCandidate *__cdecl ccm1q_construct_73(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040ed6a");

SdsNodeCandidate *__cdecl ccm1q_construct_73(SdsNodeCandidate *first, SdsNodeCandidate *second)
{
  int element_size; // eax
  SdsNodeCandidate *address_difference; // eax
  SdsNodeCandidate *element_difference; // eax
  SdsNodeCandidate *converted_right; // eax
  SdsNodeCandidate *converted_left; // eax
  SdsNodeCandidate *right_as_offset; // eax
  SdsNodeCandidate *element_size_constant; // [esp-Ch] [ebp-30h]
  SdsTypeHeaderCandidate *difference_type; // [esp-4h] [ebp-28h]
  SdsNodeCandidate *negated_right; // [esp-4h] [ebp-28h]
  SdsTypeHeaderCandidate *offset_int_type; // [esp-4h] [ebp-28h]
  SdsNodeCandidate *negated_offset; // [esp-4h] [ebp-28h]
  SdsTypeHeaderCandidate *address_int_type; // [esp+Ch] [ebp-18h]
  SdsTypeHeaderCandidate pointee_or_common_type; // [esp+18h] [ebp-Ch] BYREF
  SdsTypeHeaderCandidate *right_type; // [esp+20h] [ebp-4h]
  SdsNodeCandidate *left_node; // [esp+2Ch] [ebp+8h]
  SdsNodeCandidate *left_address; // [esp+2Ch] [ebp+8h]
  SdsNodeCandidate *right_node; // [esp+30h] [ebp+Ch]
  SdsNodeCandidate *right_address; // [esp+30h] [ebp+Ch]

  left_node = (SdsNodeCandidate *)decay_operand(first);
  right_node = (SdsNodeCandidate *)decay_operand(second);
  right_type = &right_node->type_header;
  if ( header_is_pointer(&left_node->type_header) && header_is_pointer(right_type) )
  {
    if ( types_assignable(left_node, right_type, 0) )
    {
      address_int_type = integer_type_like(&left_node->type_header, 1);
      ccm_header_base_step(&left_node->type_header, &pointee_or_common_type);
      if ( (left_node->opcode == 12 || left_node->opcode == 13)
        && (LOBYTE(right_type[1].derivation_index) == 12 || LOBYTE(right_type[1].derivation_index) == 13)
        && right_type[3].derivation_table == (SdsDerivationEntryCandidate *)left_node->value_or_left_1c )
      {
        left_node->opcode = 8;
        right_type = &right_node->type_header;
        right_node->opcode = 8;
        left_node->value_or_left_1c = left_node->value_hi_or_right_20;
        left_node->type_header.kind_qualifiers = 5;
        left_node->type_header.derivation_count = 0;
        normalize_constant(left_node);
        right_type[3].derivation_table = *(SdsDerivationEntryCandidate **)&right_type[4].kind_qualifiers;
        right_type->kind_qualifiers = 5;
        right_type->derivation_count = 0;
        normalize_constant((SdsNodeCandidate *)right_type);
      }
      left_address = convert_for_address(left_node, address_int_type);
      right_address = convert_for_address(right_node, address_int_type);
      difference_type = pointer_difference_type;
      element_size = backend_type_size_bytes(&pointee_or_common_type);
      element_size_constant = (SdsNodeCandidate *)make_typed_constant(element_size, address_int_type);
      address_difference = ccm1q_construct_73(left_address, right_address);
      element_difference = (SdsNodeCandidate *)ccm1q_construct_75(address_difference, element_size_constant, 1);
      return backend_convert_expression_type(element_difference, difference_type);
    }
    else
    {
      ccm_raw_template_message(str_cannot_subtract_pointers_to_diff);
      return (SdsNodeCandidate *)make_int_constant(0);
    }
  }
  else
  {
    pointee_or_common_type.kind_qualifiers = arithmetic_conversion_code(&left_node->type_header, right_type);
    if ( pointee_or_common_type.kind_qualifiers )
    {
      pointee_or_common_type.derivation_count = 0;
      converted_right = backend_convert_expression_type(right_node, &pointee_or_common_type);
      negated_right = (SdsNodeCandidate *)make_negate(converted_right);
      converted_left = backend_convert_expression_type(left_node, &pointee_or_common_type);
      return ccm1q_construct_72(converted_left, negated_right);
    }
    else if ( header_is_pointer(&left_node->type_header) && ccm_header_is_integer(right_type) )
    {
      offset_int_type = integer_type_like(&left_node->type_header, 1);
      right_as_offset = backend_convert_expression_type(right_node, offset_int_type);
      negated_offset = (SdsNodeCandidate *)make_negate(right_as_offset);
      return ccm1q_construct_72(left_node, negated_offset);
    }
    else
    {
      report_error_with_text(str_invalid_type_for, (int)str_op_sub);
      return (SdsNodeCandidate *)make_int_constant(0);
    }
  }
}
