/* 0040d422. Build addition. For a pointer and an integer, scale the integer by the element size. */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_binary_converted(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040c8a4");
extern _DWORD __cdecl header_is_byte_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485be3");
extern SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested) __asm__("FUN_0041fe5a");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int size_type __asm__("DAT_004bdb74");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern int __cdecl ccm1q_construct_74(int, int) __asm__("FUN_0040d7ed");
extern char no_pointer_scaling __asm__("DAT_004bd6d6");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char str_op_add[] __asm__("DAT_004a1d00");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");

SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second)
{
  SdsNodeCandidate *byte_address; // eax
  SdsNodeCandidate *byte_offset_sum; // eax
  SdsNodeCandidate *byte_offset_sum_int; // eax
  int pointee_size; // eax
  SdsNodeCandidate *pointer_address; // eax
  SdsNodeCandidate *pointer_offset_sum; // eax
  SdsNodeCandidate *pointer_offset_sum_int; // eax
  SdsNodeCandidate *converted_right; // [esp-4h] [ebp-30h]
  int scale_constant; // [esp-4h] [ebp-30h]
  SdsTypeHeaderCandidate *offset_type; // [esp+Ch] [ebp-20h]
  SdsNodeCandidate *swap_integer_left; // [esp+10h] [ebp-1Ch]
  SdsNodeCandidate *swap_left; // [esp+14h] [ebp-18h]
  SdsTypeHeaderCandidate *byte_pointer_int_type; // [esp+18h] [ebp-14h]
  SdsTypeHeaderCandidate *pointer_int_type; // [esp+18h] [ebp-14h]
  SdsTypeHeaderCandidate result_type; // [esp+20h] [ebp-Ch] BYREF
  SdsTypeHeaderCandidate *right_type; // [esp+28h] [ebp-4h]
  SdsNodeCandidate *left_node; // [esp+34h] [ebp+8h]
  SdsNodeCandidate *converted_left; // [esp+34h] [ebp+8h]
  SdsNodeCandidate *right_node; // [esp+38h] [ebp+Ch]

  left_node = (SdsNodeCandidate *)decay_operand(first);
  right_node = (SdsNodeCandidate *)decay_operand(second);
  result_type.kind_qualifiers = arithmetic_conversion_code(&left_node->type_header, &right_node->type_header);
  if ( result_type.kind_qualifiers )
  {
    result_type.derivation_count = 0;
    converted_left = backend_convert_expression_type(left_node, &result_type);
    converted_right = backend_convert_expression_type(right_node, &result_type);
    return make_binary_converted(72, converted_left, converted_right);
  }
  else
  {
    if ( header_is_byte_pointer(&right_node->type_header) )
    {
      swap_left = left_node;
      left_node = right_node;
      right_node = swap_left;
    }
    right_type = &right_node->type_header;
    if ( header_is_byte_pointer(&left_node->type_header) )
    {
      byte_pointer_int_type = integer_type_like(&left_node->type_header, 1);
      copy_words8(&result_type, right_type);
      if ( LOBYTE(right_type[1].derivation_index) == 12 )
        offset_type = (SdsTypeHeaderCandidate *)size_type;
      else
        offset_type = byte_pointer_int_type;
      right_type = &right_node->type_header;
      copy_words8(right_node, offset_type);
      normalize_constant((SdsNodeCandidate *)right_type);
      if ( (left_node->opcode == 12 || left_node->opcode == 13)
        && LOBYTE(right_type[1].derivation_index) == 8
        && (*(_WORD *)&right_type[1].kind_qualifiers & 8) == 0 )
      {
        left_node->value_hi_or_right_20 += right_node->value_or_left_1c;
        copy_words8(left_node, &result_type);
        return left_node;
      }
      else if ( LOBYTE(right_type[1].derivation_index) != 8
             || (*(_WORD *)&right_type[1].kind_qualifiers & 8) != 0
             || right_type[3].derivation_table )
      {
        byte_address = convert_for_address(left_node, byte_pointer_int_type);
        byte_offset_sum = ccm1q_construct_72(byte_address, right_node);
        byte_offset_sum_int = backend_convert_expression_type(byte_offset_sum, byte_pointer_int_type);
        return backend_convert_expression_type(byte_offset_sum_int, &result_type);
      }
      else
      {
        copy_words8(left_node, &result_type);
        return left_node;
      }
    }
    else
    {
      if ( ccm_header_is_integer(&left_node->type_header) )
      {
        swap_integer_left = left_node;
        left_node = right_node;
        right_node = swap_integer_left;
      }
      right_type = &right_node->type_header;
      if ( header_is_pointer(&left_node->type_header) && ccm_header_is_integer(right_type) )
      {
        pointer_int_type = integer_type_like(&left_node->type_header, 1);
        ccm_header_base_step(&left_node->type_header, &result_type);
        if ( !no_pointer_scaling )
        {
          pointee_size = backend_type_size_bytes(&result_type);
          scale_constant = make_typed_constant(pointee_size, pointer_int_type);
          right_node = (SdsNodeCandidate *)ccm1q_construct_74((int)right_node, scale_constant);
        }
        right_type = &right_node->type_header;
        if ( (left_node->opcode == 12 || left_node->opcode == 13)
          && LOBYTE(right_type[1].derivation_index) == 8
          && (*(_WORD *)&right_type[1].kind_qualifiers & 8) == 0 )
        {
          left_node->value_hi_or_right_20 += right_node->value_or_left_1c;
          return left_node;
        }
        else
        {
          copy_words8(&result_type, left_node);
          pointer_address = convert_for_address(left_node, pointer_int_type);
          pointer_offset_sum = ccm1q_construct_72(pointer_address, right_node);
          pointer_offset_sum_int = backend_convert_expression_type(pointer_offset_sum, pointer_int_type);
          return backend_convert_expression_type(pointer_offset_sum_int, &result_type);
        }
      }
      else
      {
        report_error_with_text(str_invalid_type_for, (int)str_op_add);
        return (SdsNodeCandidate *)make_int_constant(0);
      }
    }
  }
}
