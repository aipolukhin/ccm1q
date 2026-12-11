/* 0040f033 make_assignment (READ: assignment-class binary node (opcode, left, right): "invalid left side for assignment", "incompatible type") */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_incompatible_type_right_side_i[] __asm__("s_incompatible_type_-_right_side_i_004a1d78");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern char str_invalid_left_side_for_assignment[] __asm__("s_invalid_left_side_for_assignment_004a1da0");
extern char opt_50_dialect __asm__("DAT_004be690");
extern SdsNodeCandidate *__cdecl cxx_find_indirection_operand(const SdsNodeCandidate *) __asm__("FUN_0042c147");
extern int __cdecl cxx_is_class_conditional(const SdsNodeCandidate *) __asm__("FUN_0042c1dd");
extern char str_no_conversion_to_enumeration_typ[] __asm__("s_no_conversion_to_enumeration_typ_004a1dc4");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *) __asm__("FUN_0042bf78");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl convert_for_assignment(SdsTypeHeaderCandidate *first_type, SdsNodeCandidate *node, int a3) __asm__("FUN_0040bcb5");
extern SdsNodeCandidate *__cdecl cxx_assign_member_pointer(SdsNodeCandidate *target, SdsNodeCandidate *value, SdsTypeHeaderCandidate *target_type) __asm__("FUN_0045cd00");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *) __asm__("FUN_0043a8b0");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl cxx_is_class_temporary(const SdsNodeCandidate *) __asm__("FUN_0043aa66");
extern int __cdecl make_node(char, int, int, int) __asm__("FUN_0040b6ba");
extern int __cdecl has_side_effects(int a1) __asm__("FUN_0040b7cf");
extern char backend_normalized_opcodes[] __asm__("DAT_004bdb10");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 a1, unsigned int a2, _DWORD *a3) __asm__("FUN_0040b670");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern char shift_assignments_normalized __asm__("DAT_004ac114");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested) __asm__("FUN_0041fe5a");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern _DWORD __cdecl header_is_byte_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485be3");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char str_op_assign_add[] __asm__("DAT_004a1de8");
extern char str_op_assign_sub[] __asm__("DAT_004a1dec");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern int __cdecl ccm1q_construct_74(int, int) __asm__("FUN_0040d7ed");
extern char no_pointer_scaling __asm__("DAT_004bd6d6");
extern BOOL __cdecl nonzero(_DWORD *) __asm__("FUN_0048f850");
extern char str_op_assign_mod[] __asm__("DAT_004a1df0");
extern char str_op_assign_mul[] __asm__("DAT_004a1df4");
extern char str_op_assign_div[] __asm__("DAT_004a1df8");
extern char str_cannot_divide_by_zero[] __asm__("s_cannot_divide_by_zero_004a1c38");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern _DWORD __cdecl power_of_two(unsigned int) __asm__("FUN_0048ff80");
extern char str_op_assign_lshift[] __asm__("DAT_004a1dfc");
extern char str_op_assign_rshift[] __asm__("DAT_004a1e00");
extern SdsTypeHeaderCandidate shift_count_type __asm__("DAT_004b4b50");
extern char str_op_assign_or[] __asm__("DAT_004a1e04");
extern char str_op_assign_xor[] __asm__("DAT_004a1e08");
extern char str_op_assign_and[] __asm__("DAT_004a1e0c");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bassign[] __asm__("s_bassign_004a1e10");
SdsNodeCandidate *__cdecl make_assignment(int assignment_opcode, _BYTE *raw_left_operand, SdsNodeCandidate *raw_right_operand) __asm__("FUN_0040f033");

SdsNodeCandidate *__cdecl make_assignment(int assignment_opcode, _BYTE *raw_left_operand, SdsNodeCandidate *raw_right_operand)
{
  SdsNodeCandidate *normalized_result; // eax
  _BYTE *conditional_address; // eax
  SdsNodeCandidate *normalized_binary_node; // eax
  SdsNodeCandidate *commuted_binary_node; // eax
  SdsNodeCandidate *normalized_unary_node; // eax
  int element_size_bytes; // eax
  int element_size_constant; // eax
  SdsNodeCandidate *scaled_offset_node; // eax
  int right_size_bytes; // ebx
  SdsNodeCandidate *multiply_shift_count; // eax
  _WORD *product_left_copy; // eax
  _WORD *assigned_left_copy; // eax
  SdsNodeCandidate *modulo_mask_constant; // eax
  SdsNodeCandidate *divide_shift_count; // eax
  SdsNodeCandidate *zero_constant; // eax
  SdsNodeCandidate *product_node; // [esp-4h] [ebp-6Ch]
  char left_opcode; // [esp+24h] [ebp-44h]
  SdsTypeHeaderCandidate *nested_assign_left; // [esp+28h] [ebp-40h]
  SdsTypeHeaderCandidate *nested_left_address; // [esp+28h] [ebp-40h]
  SdsTypeHeaderCandidate *right_left_child; // [esp+28h] [ebp-40h]
  int right_opcode; // [esp+2Ch] [ebp-3Ch]
  unsigned int nested_assign_right; // [esp+30h] [ebp-38h]
  int right_right_child; // [esp+30h] [ebp-38h]
  SdsTypeHeaderCandidate *pointer_integer_type; // [esp+38h] [ebp-30h]
  unsigned int right_constant_value; // [esp+3Ch] [ebp-2Ch]
  int left_width_bits; // [esp+3Ch] [ebp-2Ch]
  SdsTypeHeaderCandidate right_type; // [esp+44h] [ebp-24h] BYREF
  SdsTypeHeaderCandidate left_type; // [esp+4Ch] [ebp-1Ch] BYREF
  SdsTypeHeaderCandidate common_type; // [esp+54h] [ebp-14h] BYREF
  _DWORD *power_decomposition; // [esp+5Ch] [ebp-Ch]
  int width_mask; // [esp+60h] [ebp-8h]
  SdsNodeCandidate *right_node; // [esp+64h] [ebp-4h]
  SdsTypeHeaderCandidate *left_operand; // [esp+74h] [ebp+Ch]
  SdsNodeCandidate *right_operand; // [esp+78h] [ebp+10h]

  left_operand = (SdsTypeHeaderCandidate *)decay_operand(raw_left_operand);
  right_operand = (SdsNodeCandidate *)decay_operand(raw_right_operand);
  right_node = right_operand;
  copy_words8(&left_type, left_operand);
  copy_words8(&right_type, right_node);
  if ( header_is_void(&right_type) )
  {
    ccm_raw_template_message(str_incompatible_type_right_side_i);
    return (SdsNodeCandidate *)make_int_constant(0);
  }
  if ( LOBYTE(left_operand[1].derivation_index) != 19
    && LOBYTE(left_operand[1].derivation_index) != 10
    && (!opt_50_dialect || !cxx_find_indirection_operand((const SdsNodeCandidate *)left_operand) && !cxx_is_class_conditional((const SdsNodeCandidate *)left_operand)) )
  {
    ccm_raw_template_message(str_invalid_left_side_for_assignment);
    return (SdsNodeCandidate *)make_int_constant(0);
  }
  if ( opt_50_dialect && assignment_opcode != 51 && type_base_code(&left_type) == 9 )
    ccm_raw_template_message(str_no_conversion_to_enumeration_typ);
  if ( LOBYTE(left_operand[1].derivation_index) == 96 || LOBYTE(left_operand[1].derivation_index) == 97 )
  {
    conditional_address = (_BYTE *)cxx_member_address((SdsNodeCandidate *)left_operand);
    left_operand = (SdsTypeHeaderCandidate *)make_indirection(conditional_address);
  }
  switch ( assignment_opcode )
  {
    case '3':
      right_operand = convert_for_assignment(&left_type, right_operand, 0);
      if ( !right_operand )
        return (SdsNodeCandidate *)make_int_constant(0);
      if ( !opt_50_dialect )
        goto LABEL_30;
      if ( derivation_has_kind16(&left_type) )
        return (SdsNodeCandidate *)cxx_assign_member_pointer((SdsNodeCandidate *)left_operand, right_operand, &left_type);
      right_node = right_operand;
      nested_assign_left = (SdsTypeHeaderCandidate *)right_operand->value_or_left_1c;
      nested_assign_right = right_operand->value_hi_or_right_20;
      if ( right_operand->opcode == 51 )
      {
        if ( cxx_is_class_temporary((const SdsNodeCandidate *)&right_operand->type_header) )
        {
          if ( (backend_opcode_class_flags[*(char *)(nested_assign_right + 10)] & 2) != 0
            && LOBYTE(nested_assign_left[1].derivation_index) == 19 )
          {
            if ( is_struct_or_union_type(nested_assign_left) )
            {
              if ( !cxx_type_needs_destruction(nested_assign_left) )
              {
                nested_left_address = (SdsTypeHeaderCandidate *)nested_assign_left[3].derivation_table;
                if ( LOBYTE(nested_left_address[1].derivation_index) == 9
                  && (nested_left_address[3].derivation_table[1].kind_or_flags & 0x400000) != 0 )
                {
                  copy_words8((_DWORD *)nested_assign_right, right_operand);
                  right_operand = (SdsNodeCandidate *)nested_assign_right;
                }
              }
            }
          }
        }
      }
LABEL_30:
      right_node = right_operand;
      right_opcode = (char)right_operand->opcode;
      right_right_child = right_operand->value_hi_or_right_20;
      right_left_child = (SdsTypeHeaderCandidate *)right_operand->value_or_left_1c;
      if ( has_side_effects((int)left_operand) || !backend_normalized_opcodes[right_opcode] )
        return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      switch ( right_opcode )
      {
        case 16:
        case 17:
          if ( !ccm_same_expression((int)left_operand, (int)right_left_child) )
            return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
          normalized_unary_node = make_unary_node(backend_normalized_opcodes[right_opcode], (unsigned int)right_left_child, right_left_child);
          return backend_convert_expression_type(normalized_unary_node, &left_type);
        case 72:
        case 73:
        case 74:
        case 75:
        case 80:
        case 83:
        case 84:
        case 85:
          goto LABEL_34;
        case 81:
        case 82:
          if ( !shift_assignments_normalized )
            return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
LABEL_34:
          if ( ccm_same_expression((int)left_operand, (int)right_left_child) )
          {
            normalized_binary_node = (SdsNodeCandidate *)make_node(backend_normalized_opcodes[right_opcode], (int)right_left_child, right_right_child, (int)right_left_child);
            normalized_result = backend_convert_expression_type(normalized_binary_node, &left_type);
          }
          else
          {
            switch ( right_opcode )
            {
              case 'H':
              case 'J':
              case 'S':
              case 'T':
              case 'U':
                if ( !ccm_same_expression((int)left_operand, right_right_child) )
                  return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
                commuted_binary_node = (SdsNodeCandidate *)make_node(backend_normalized_opcodes[right_opcode], right_right_child, (int)right_left_child, right_right_child);
                normalized_result = backend_convert_expression_type(commuted_binary_node, &left_type);
                break;
              default:
                return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
            }
          }
          break;
        default:
          return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      }
      return normalized_result;
    case '4':
    case '5':
      common_type.kind_qualifiers = arithmetic_conversion_code(&left_type, &right_type);
      if ( !common_type.kind_qualifiers )
      {
        if ( !header_is_pointer(&left_type) )
          goto LABEL_74;
        pointer_integer_type = integer_type_like(&left_type, 1);
        if ( header_is_byte_pointer(&left_type) )
        {
          if ( right_node->opcode != 8 || (right_node->flags_candidate & 8) != 0 || right_node->value_or_left_1c )
          {
            right_node = right_operand;
            copy_words8(right_operand, pointer_integer_type);
            normalize_constant(right_node);
            copy_words8(left_operand, &right_type);
            return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&right_type);
          }
          else
          {
            copy_words8(left_operand, &right_type);
            return (SdsNodeCandidate *)left_operand;
          }
        }
        if ( !ccm_header_is_integer(&right_type) )
        {
LABEL_74:
          report_error_with_text(str_invalid_type_for, (int)&str_op_assign_add[(str_op_assign_sub - str_op_assign_add) & ((assignment_opcode == 52) - 1)]);
          return (SdsNodeCandidate *)make_int_constant(0);
        }
        if ( right_node->opcode == 8 && (right_node->flags_candidate & 8) == 0 && !right_node->value_or_left_1c )
          return (SdsNodeCandidate *)left_operand;
        ccm_header_base_step(&left_type, &common_type);
        if ( !no_pointer_scaling )
        {
          element_size_bytes = backend_type_size_bytes(&common_type);
          element_size_constant = make_typed_constant(element_size_bytes, pointer_integer_type);
          scaled_offset_node = (SdsNodeCandidate *)ccm1q_construct_74((int)right_operand, element_size_constant);
          right_operand = backend_convert_expression_type(scaled_offset_node, pointer_integer_type);
        }
        return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      }
      common_type.derivation_count = 0;
      right_operand = backend_convert_expression_type(right_operand, &common_type);
      right_node = right_operand;
      if ( right_operand->opcode != 8 || (right_node->flags_candidate & 8) != 0 )
        goto LABEL_56;
      if ( ccm_header_is_integer(&common_type) )
      {
        if ( !right_node->value_or_left_1c )
          return (SdsNodeCandidate *)left_operand;
LABEL_56:
        if ( ccm_header_is_integer(&common_type) )
          right_operand = backend_convert_expression_type(right_operand, &left_type);
        return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      }
      if ( nonzero(&right_node->value_or_left_1c) )
        goto LABEL_56;
      return (SdsNodeCandidate *)left_operand;
    case '6':
    case '7':
      goto LABEL_78;
    case '8':
      if ( !ccm_header_is_integer(&left_type) || !ccm_header_is_integer(&right_type) )
      {
        report_error_with_text(str_invalid_type_for, (int)str_op_assign_mod);
        return (SdsNodeCandidate *)make_int_constant(0);
      }
LABEL_78:
      common_type.kind_qualifiers = arithmetic_conversion_code(&left_type, &right_type);
      if ( !common_type.kind_qualifiers )
      {
        report_error_with_text(str_invalid_type_for, (int)&str_op_assign_mul[(str_op_assign_div - str_op_assign_mul) & ((assignment_opcode == 54) - 1)]);
        return (SdsNodeCandidate *)make_int_constant(0);
      }
      common_type.derivation_count = 0;
      if ( assignment_opcode == 54 && ccm_header_is_integer(&common_type) )
        goto LABEL_81;
      if ( ((left_type.kind_qualifiers & 0x20 ^ right_type.kind_qualifiers) & 0x20) != 0 || !ccm_header_is_integer(&common_type) )
      {
        right_operand = backend_convert_expression_type(right_operand, &common_type);
      }
      else
      {
        right_size_bytes = backend_type_size_bytes(&right_type);
        if ( right_size_bytes <= backend_type_size_bytes(&left_type) )
LABEL_81:
          right_operand = backend_convert_expression_type(right_operand, &left_type);
        else
          right_operand = backend_convert_expression_type(right_operand, &right_type);
      }
      right_node = right_operand;
      if ( right_operand->opcode != 8 || (right_node->flags_candidate & 8) != 0 )
        return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      if ( ccm_header_is_integer(&common_type) )
      {
        right_constant_value = right_node->value_or_left_1c;
        if ( !right_constant_value )
        {
          if ( assignment_opcode == 54 )
            goto LABEL_118;
LABEL_93:
          ccm_raw_template_message(str_cannot_divide_by_zero);
          return (SdsNodeCandidate *)make_int_constant(0);
        }
        if ( right_constant_value != 1 )
        {
          if ( assignment_opcode == 54 )
          {
            left_opcode = left_operand[1].derivation_index;
            if ( !has_side_effects((int)left_operand)
              && (left_opcode != 19 || (backend_opcode_class_flags[SBYTE2(left_operand[3].derivation_table[1].kind_or_flags)] & 0x10) != 0)
              && (left_opcode == 19 || (backend_opcode_class_flags[left_opcode] & 0x10) != 0) )
            {
              product_left_copy = copy_expression_tree(left_operand);
              product_node = (SdsNodeCandidate *)ccm1q_construct_74((int)product_left_copy, (int)right_operand);
              assigned_left_copy = copy_expression_tree(left_operand);
              return (SdsNodeCandidate *)make_assignment(51, assigned_left_copy, product_node);
            }
            if ( left_opcode == 19 )
            {
              power_decomposition = (_DWORD *)power_of_two(right_constant_value);
              if ( !*power_decomposition && !power_decomposition[1] )
              {
                multiply_shift_count = (SdsNodeCandidate *)make_int_constant(power_decomposition[3]);
                return (SdsNodeCandidate *)make_assignment(68, left_operand, multiply_shift_count);
              }
            }
          }
          else if ( (left_type.kind_qualifiers & 0x20) != 0 )
          {
            power_decomposition = (_DWORD *)power_of_two(right_constant_value);
            if ( !*power_decomposition && !power_decomposition[1] )
            {
              if ( assignment_opcode == 56 )
              {
                modulo_mask_constant = (SdsNodeCandidate *)make_typed_constant(power_decomposition[2] - 1, &common_type);
                return (SdsNodeCandidate *)make_assignment(69, left_operand, modulo_mask_constant);
              }
              else
              {
                divide_shift_count = (SdsNodeCandidate *)make_int_constant(power_decomposition[3]);
                return (SdsNodeCandidate *)make_assignment(67, left_operand, divide_shift_count);
              }
            }
          }
          return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
        }
        if ( assignment_opcode != 56 )
          return (SdsNodeCandidate *)left_operand;
      }
      else
      {
        if ( nonzero(&right_node->value_or_left_1c) )
          return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
        if ( assignment_opcode != 54 )
          goto LABEL_93;
      }
LABEL_118:
      zero_constant = (SdsNodeCandidate *)make_int_constant(0);
      return (SdsNodeCandidate *)make_assignment(51, left_operand, zero_constant);
    case 'C':
    case 'D':
      if ( !ccm_header_is_integer(&left_type) || !ccm_header_is_integer(&right_type) )
      {
        report_error_with_text(str_invalid_type_for, (int)&str_op_assign_lshift[(str_op_assign_rshift - str_op_assign_lshift) & ((assignment_opcode == 68) - 1)]);
        return (SdsNodeCandidate *)make_int_constant(0);
      }
      right_operand = backend_convert_expression_type(right_operand, &shift_count_type);
      right_node = right_operand;
      if ( right_operand->opcode != 8 || (right_node->flags_candidate & 8) != 0 || right_node->value_or_left_1c )
        return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      return (SdsNodeCandidate *)left_operand;
    case 'E':
    case 'F':
    case 'G':
      if ( !ccm_header_is_integer(&left_type) || !ccm_header_is_integer(&right_type) )
      {
        if ( assignment_opcode == 71 )
        {
          report_error_with_text(str_invalid_type_for, (int)str_op_assign_or);
        }
        else if ( assignment_opcode == 70 )
        {
          report_error_with_text(str_invalid_type_for, (int)str_op_assign_xor);
        }
        else
        {
          report_error_with_text(str_invalid_type_for, (int)str_op_assign_and);
        }
        return (SdsNodeCandidate *)make_int_constant(0);
      }
      right_operand = backend_convert_expression_type(right_operand, &left_type);
      right_node = right_operand;
      if ( right_operand->opcode != 8 || (right_node->flags_candidate & 8) != 0 )
        return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      if ( !right_node->value_or_left_1c )
      {
        if ( assignment_opcode == 71 || assignment_opcode == 70 )
          return (SdsNodeCandidate *)left_operand;
        else
          return (SdsNodeCandidate *)make_assignment(51, left_operand, right_operand);
      }
      if ( assignment_opcode == 69 )
      {
        left_width_bits = backend_type_size_bytes(&left_type);
        if ( !header_is_bit_field(&left_type) )
          left_width_bits *= 8;
        width_mask = low_bit_masks[left_width_bits];
        if ( (width_mask & right_node->value_or_left_1c) == width_mask )
          return (SdsNodeCandidate *)left_operand;
      }
      return (SdsNodeCandidate *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
    default:
      return (SdsNodeCandidate *)ccm_template_error(str_bassign);
  }
}
