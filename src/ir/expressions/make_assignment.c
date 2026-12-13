#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_incompatible_type_right_side_i[];
extern int __cdecl make_int_constant(int);
extern int __cdecl header_is_void(unsigned char *);
extern char str_invalid_left_side_for_assignment[];
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
extern int __cdecl cxx_is_class_conditional(const SdsExpression *);
extern char str_no_conversion_to_enumeration_typ[];
extern int __cdecl type_base_code(unsigned char *);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *);
extern int __cdecl make_indirection(unsigned char *);
extern SdsExpression *__cdecl convert_for_assignment(SdsTypeHeader *first_type, SdsExpression *node, int);
extern SdsExpression *__cdecl cxx_assign_member_pointer(SdsExpression *target, SdsExpression *value, SdsTypeHeader *target_type);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int __cdecl cxx_is_class_temporary(const SdsExpression *);
extern int __cdecl make_node(char, int, int, int);
extern int __cdecl has_side_effects(int);
extern char backend_normalized_opcodes[];
extern int __cdecl ccm_same_expression(int, int);
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern char shift_assignments_normalized;
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested);
extern void __cdecl normalize_constant(SdsExpression *node);
extern unsigned int __cdecl header_is_byte_pointer(SdsTypeHeader *type_header);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_assign_add[];
extern char str_op_assign_sub[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl make_typed_constant(int, unsigned int *);
extern int __cdecl make_multiplication_expression(int, int);
extern char no_pointer_scaling;
extern int __cdecl nonzero(unsigned int *);
extern char str_op_assign_mod[];
extern char str_op_assign_mul[];
extern char str_op_assign_div[];
extern char str_cannot_divide_by_zero[];
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern unsigned int __cdecl power_of_two(unsigned int);
extern char str_op_assign_lshift[];
extern char str_op_assign_rshift[];
extern SdsTypeHeader shift_count_type;
extern char str_op_assign_or[];
extern char str_op_assign_xor[];
extern char str_op_assign_and[];
extern int __cdecl header_is_bit_field(unsigned char *);
extern int low_bit_masks[34];
extern int __cdecl ccm_template_error(char *Source);
extern char str_bassign[];
SdsExpression *__cdecl make_assignment(int assignment_opcode, unsigned char *raw_left_operand, SdsExpression *raw_right_operand);

SdsExpression *__cdecl make_assignment(int assignment_opcode, unsigned char *raw_left_operand, SdsExpression *raw_right_operand)
{
  SdsExpression *normalized_result;
  unsigned char *conditional_address;
  SdsExpression *normalized_binary_node;
  SdsExpression *commuted_binary_node;
  SdsExpression *normalized_unary_node;
  int element_size_bytes;
  int element_size_constant;
  SdsExpression *scaled_offset_node;
  int right_size_bytes;
  SdsExpression *multiply_shift_count;
  unsigned short *product_left_copy;
  unsigned short *assigned_left_copy;
  SdsExpression *modulo_mask_constant;
  SdsExpression *divide_shift_count;
  SdsExpression *zero_constant;
  SdsExpression *product_node;
  char left_opcode;
  SdsTypeHeader *nested_assign_left;
  SdsTypeHeader *nested_left_address;
  SdsTypeHeader *right_left_child;
  int right_opcode;
  unsigned int nested_assign_right;
  int right_right_child;
  SdsTypeHeader *pointer_integer_type;
  unsigned int right_constant_value;
  int left_width_bits;
  SdsTypeHeader right_type;
  SdsTypeHeader left_type;
  SdsTypeHeader common_type;
  unsigned int *power_decomposition;
  int width_mask;
  SdsExpression *right_node;
  SdsTypeHeader *left_operand;
  SdsExpression *right_operand;

  left_operand = (SdsTypeHeader *)decay_operand(raw_left_operand);
  right_operand = (SdsExpression *)decay_operand(raw_right_operand);
  right_node = right_operand;
  copy_words8(&left_type, left_operand);
  copy_words8(&right_type, right_node);
  if ( header_is_void(&right_type) )
  {
    ccm_raw_template_message(str_incompatible_type_right_side_i);
    return (SdsExpression *)make_int_constant(0);
  }
  if ( CCM1Q_LOW_U8(left_operand[1].derivation_index) != 19
    && CCM1Q_LOW_U8(left_operand[1].derivation_index) != 10
    && (!compiler_options.dialect || !cxx_find_indirection_operand((const SdsExpression *)left_operand) && !cxx_is_class_conditional((const SdsExpression *)left_operand)) )
  {
    ccm_raw_template_message(str_invalid_left_side_for_assignment);
    return (SdsExpression *)make_int_constant(0);
  }
  if ( compiler_options.dialect && assignment_opcode != EXPR_ASSIGN && type_base_code(&left_type) == 9 )
    ccm_raw_template_message(str_no_conversion_to_enumeration_typ);
  if ( CCM1Q_LOW_U8(left_operand[1].derivation_index) == 96 || CCM1Q_LOW_U8(left_operand[1].derivation_index) == 97 )
  {
    conditional_address = (unsigned char *)cxx_member_address((SdsExpression *)left_operand);
    left_operand = (SdsTypeHeader *)make_indirection(conditional_address);
  }
  switch ( assignment_opcode )
  {
    case '3':
      right_operand = convert_for_assignment(&left_type, right_operand, 0);
      if ( !right_operand )
        return (SdsExpression *)make_int_constant(0);
      if ( !compiler_options.dialect )
        goto inspect_right_expression;
      if ( derivation_has_kind16(&left_type) )
        return (SdsExpression *)cxx_assign_member_pointer((SdsExpression *)left_operand, right_operand, &left_type);
      right_node = right_operand;
      nested_assign_left = (SdsTypeHeader *)right_operand->value_or_left;
      nested_assign_right = right_operand->high_word_or_right;
      if ( right_operand->opcode == EXPR_ASSIGN )
      {
        if ( cxx_is_class_temporary((const SdsExpression *)&right_operand->type_header) )
        {
          if ( (backend_opcode_class_flags[*(char *)(nested_assign_right + 10)] & EXPR_CLASS_CALL) != 0
            && CCM1Q_LOW_U8(nested_assign_left[1].derivation_index) == 19 )
          {
            if ( is_struct_or_union_type(nested_assign_left) )
            {
              if ( !cxx_type_needs_destruction(nested_assign_left) )
              {
                nested_left_address = (SdsTypeHeader *)nested_assign_left[3].derivation_table;
                if ( CCM1Q_LOW_U8(nested_left_address[1].derivation_index) == 9
                  && (nested_left_address[3].derivation_table[1].kind_or_flags & 0x400000) != 0 )
                {
                  copy_words8((unsigned int *)nested_assign_right, right_operand);
                  right_operand = (SdsExpression *)nested_assign_right;
                }
              }
            }
          }
        }
      }
inspect_right_expression:
      right_node = right_operand;
      right_opcode = (char)right_operand->opcode;
      right_right_child = right_operand->high_word_or_right;
      right_left_child = (SdsTypeHeader *)right_operand->value_or_left;
      if ( has_side_effects((int)left_operand) || !backend_normalized_opcodes[right_opcode] )
        return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      switch ( right_opcode )
      {
        case 16:
        case 17:
          if ( !ccm_same_expression((int)left_operand, (int)right_left_child) )
            return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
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
          goto normalize_matching_binary_assignment;
        case 81:
        case 82:
          if ( !shift_assignments_normalized )
            return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
normalize_matching_binary_assignment:
          if ( ccm_same_expression((int)left_operand, (int)right_left_child) )
          {
            normalized_binary_node = (SdsExpression *)make_node(backend_normalized_opcodes[right_opcode], (int)right_left_child, right_right_child, (int)right_left_child);
            normalized_result = backend_convert_expression_type(normalized_binary_node, &left_type);
          }
          else
          {
            switch ( right_opcode )
            {
              case EXPR_ADD:
              case EXPR_MULTIPLY:
              case EXPR_BITWISE_AND:
              case EXPR_BITWISE_XOR:
              case EXPR_BITWISE_OR:
                if ( !ccm_same_expression((int)left_operand, right_right_child) )
                  return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
                commuted_binary_node = (SdsExpression *)make_node(backend_normalized_opcodes[right_opcode], right_right_child, (int)right_left_child, right_right_child);
                normalized_result = backend_convert_expression_type(commuted_binary_node, &left_type);
                break;
              default:
                return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
            }
          }
          break;
        default:
          return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      }
      return normalized_result;
    case '4':
    case '5':
      common_type.kind_qualifiers = arithmetic_conversion_code(&left_type, &right_type);
      if ( !common_type.kind_qualifiers )
      {
        if ( !header_is_pointer(&left_type) )
          goto report_invalid_additive_assignment;
        pointer_integer_type = integer_type_like(&left_type, 1);
        if ( header_is_byte_pointer(&left_type) )
        {
          if ( right_node->opcode != EXPR_CONSTANT || (right_node->flags & 8) != 0 || right_node->value_or_left )
          {
            right_node = right_operand;
            copy_words8(right_operand, pointer_integer_type);
            normalize_constant(right_node);
            copy_words8(left_operand, &right_type);
            return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&right_type);
          }
          else
          {
            copy_words8(left_operand, &right_type);
            return (SdsExpression *)left_operand;
          }
        }
        if ( !ccm_header_is_integer(&right_type) )
        {
report_invalid_additive_assignment:
          report_error_with_text(str_invalid_type_for, (int)&str_op_assign_add[(str_op_assign_sub - str_op_assign_add) & ((assignment_opcode == EXPR_ADD_ASSIGN) - 1)]);
          return (SdsExpression *)make_int_constant(0);
        }
        if ( right_node->opcode == EXPR_CONSTANT && (right_node->flags & 8) == 0 && !right_node->value_or_left )
          return (SdsExpression *)left_operand;
        ccm_header_base_step(&left_type, &common_type);
        if ( !no_pointer_scaling )
        {
          element_size_bytes = backend_type_size_bytes(&common_type);
          element_size_constant = make_typed_constant(element_size_bytes, pointer_integer_type);
          scaled_offset_node = (SdsExpression *)make_multiplication_expression((int)right_operand, element_size_constant);
          right_operand = backend_convert_expression_type(scaled_offset_node, pointer_integer_type);
        }
        return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      }
      common_type.derivation_count = 0;
      right_operand = backend_convert_expression_type(right_operand, &common_type);
      right_node = right_operand;
      if ( right_operand->opcode != EXPR_CONSTANT || (right_node->flags & 8) != 0 )
        goto build_additive_assignment;
      if ( ccm_header_is_integer(&common_type) )
      {
        if ( !right_node->value_or_left )
          return (SdsExpression *)left_operand;
build_additive_assignment:
        if ( ccm_header_is_integer(&common_type) )
          right_operand = backend_convert_expression_type(right_operand, &left_type);
        return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      }
      if ( nonzero(&right_node->value_or_left) )
        goto build_additive_assignment;
      return (SdsExpression *)left_operand;
    case '6':
    case '7':
      goto select_arithmetic_conversion;
    case '8':
      if ( !ccm_header_is_integer(&left_type) || !ccm_header_is_integer(&right_type) )
      {
        report_error_with_text(str_invalid_type_for, (int)str_op_assign_mod);
        return (SdsExpression *)make_int_constant(0);
      }
select_arithmetic_conversion:
      common_type.kind_qualifiers = arithmetic_conversion_code(&left_type, &right_type);
      if ( !common_type.kind_qualifiers )
      {
        report_error_with_text(str_invalid_type_for, (int)&str_op_assign_mul[(str_op_assign_div - str_op_assign_mul) & ((assignment_opcode == EXPR_MULTIPLY_ASSIGN) - 1)]);
        return (SdsExpression *)make_int_constant(0);
      }
      common_type.derivation_count = 0;
      if ( assignment_opcode == EXPR_MULTIPLY_ASSIGN && ccm_header_is_integer(&common_type) )
        goto convert_to_left_type;
      if ( ((left_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED ^ right_type.kind_qualifiers) & CCM1Q_TYPE_UNSIGNED) != 0 || !ccm_header_is_integer(&common_type) )
      {
        right_operand = backend_convert_expression_type(right_operand, &common_type);
      }
      else
      {
        right_size_bytes = backend_type_size_bytes(&right_type);
        if ( right_size_bytes <= backend_type_size_bytes(&left_type) )
convert_to_left_type:
          right_operand = backend_convert_expression_type(right_operand, &left_type);
        else
          right_operand = backend_convert_expression_type(right_operand, &right_type);
      }
      right_node = right_operand;
      if ( right_operand->opcode != EXPR_CONSTANT || (right_node->flags & 8) != 0 )
        return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      if ( ccm_header_is_integer(&common_type) )
      {
        right_constant_value = right_node->value_or_left;
        if ( !right_constant_value )
        {
          if ( assignment_opcode == EXPR_MULTIPLY_ASSIGN )
            goto replace_product_with_zero_assignment;
report_division_by_zero:
          ccm_raw_template_message(str_cannot_divide_by_zero);
          return (SdsExpression *)make_int_constant(0);
        }
        if ( right_constant_value != 1 )
        {
          if ( assignment_opcode == EXPR_MULTIPLY_ASSIGN )
          {
            left_opcode = left_operand[1].derivation_index;
            if ( !has_side_effects((int)left_operand)
              && (left_opcode != EXPR_INDIRECTION || (backend_opcode_class_flags[CCM1Q_SIGNED_BYTE_2(left_operand[3].derivation_table[1].kind_or_flags)] & 0x10) != 0)
              && (left_opcode == EXPR_INDIRECTION || (backend_opcode_class_flags[left_opcode] & EXPR_CLASS_LEAF) != 0) )
            {
              product_left_copy = copy_expression_tree(left_operand);
              product_node = (SdsExpression *)make_multiplication_expression((int)product_left_copy, (int)right_operand);
              assigned_left_copy = copy_expression_tree(left_operand);
              return (SdsExpression *)make_assignment(EXPR_ASSIGN, assigned_left_copy, product_node);
            }
            if ( left_opcode == EXPR_INDIRECTION )
            {
              power_decomposition = (unsigned int *)power_of_two(right_constant_value);
              if ( !*power_decomposition && !power_decomposition[1] )
              {
                multiply_shift_count = (SdsExpression *)make_int_constant(power_decomposition[3]);
                return (SdsExpression *)make_assignment(EXPR_SHIFT_LEFT_ASSIGN, left_operand, multiply_shift_count);
              }
            }
          }
          else if ( (left_type.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
          {
            power_decomposition = (unsigned int *)power_of_two(right_constant_value);
            if ( !*power_decomposition && !power_decomposition[1] )
            {
              if ( assignment_opcode == EXPR_REMAINDER_ASSIGN )
              {
                modulo_mask_constant = (SdsExpression *)make_typed_constant(power_decomposition[2] - 1, &common_type);
                return (SdsExpression *)make_assignment(EXPR_AND_ASSIGN, left_operand, modulo_mask_constant);
              }
              else
              {
                divide_shift_count = (SdsExpression *)make_int_constant(power_decomposition[3]);
                return (SdsExpression *)make_assignment(EXPR_SHIFT_RIGHT_ASSIGN, left_operand, divide_shift_count);
              }
            }
          }
          return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
        }
        if ( assignment_opcode != EXPR_REMAINDER_ASSIGN )
          return (SdsExpression *)left_operand;
      }
      else
      {
        if ( nonzero(&right_node->value_or_left) )
          return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
        if ( assignment_opcode != EXPR_MULTIPLY_ASSIGN )
          goto report_division_by_zero;
      }
replace_product_with_zero_assignment:
      zero_constant = (SdsExpression *)make_int_constant(0);
      return (SdsExpression *)make_assignment(EXPR_ASSIGN, left_operand, zero_constant);
    case 'C':
    case 'D':
      if ( !ccm_header_is_integer(&left_type) || !ccm_header_is_integer(&right_type) )
      {
        report_error_with_text(str_invalid_type_for, (int)&str_op_assign_lshift[(str_op_assign_rshift - str_op_assign_lshift) & ((assignment_opcode == EXPR_SHIFT_LEFT_ASSIGN) - 1)]);
        return (SdsExpression *)make_int_constant(0);
      }
      right_operand = backend_convert_expression_type(right_operand, &shift_count_type);
      right_node = right_operand;
      if ( right_operand->opcode != EXPR_CONSTANT || (right_node->flags & 8) != 0 || right_node->value_or_left )
        return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      return (SdsExpression *)left_operand;
    case 'E':
    case 'F':
    case 'G':
      if ( !ccm_header_is_integer(&left_type) || !ccm_header_is_integer(&right_type) )
      {
        if ( assignment_opcode == EXPR_OR_ASSIGN )
        {
          report_error_with_text(str_invalid_type_for, (int)str_op_assign_or);
        }
        else if ( assignment_opcode == EXPR_XOR_ASSIGN )
        {
          report_error_with_text(str_invalid_type_for, (int)str_op_assign_xor);
        }
        else
        {
          report_error_with_text(str_invalid_type_for, (int)str_op_assign_and);
        }
        return (SdsExpression *)make_int_constant(0);
      }
      right_operand = backend_convert_expression_type(right_operand, &left_type);
      right_node = right_operand;
      if ( right_operand->opcode != EXPR_CONSTANT || (right_node->flags & 8) != 0 )
        return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
      if ( !right_node->value_or_left )
      {
        if ( assignment_opcode == EXPR_OR_ASSIGN || assignment_opcode == EXPR_XOR_ASSIGN )
          return (SdsExpression *)left_operand;
        else
          return (SdsExpression *)make_assignment(EXPR_ASSIGN, left_operand, right_operand);
      }
      if ( assignment_opcode == EXPR_AND_ASSIGN )
      {
        left_width_bits = backend_type_size_bytes(&left_type);
        if ( !header_is_bit_field(&left_type) )
          left_width_bits *= 8;
        width_mask = low_bit_masks[left_width_bits];
        if ( (width_mask & right_node->value_or_left) == width_mask )
          return (SdsExpression *)left_operand;
      }
      return (SdsExpression *)make_node(assignment_opcode, (int)left_operand, (int)right_operand, (int)&left_type);
    default:
      return (SdsExpression *)ccm_template_error(str_bassign);
  }
}
