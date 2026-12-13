/* Build addition. For a pointer and an integer, scale the integer by the element size. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_binary_converted(int opcode, SdsExpression *first, SdsExpression *second);
extern unsigned int __cdecl header_is_byte_pointer(SdsTypeHeader *type_header);
extern SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int size_type;
extern void __cdecl normalize_constant(SdsExpression *node);
extern SdsExpression *__cdecl convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl make_typed_constant(int, unsigned int *);
extern int __cdecl make_multiplication_expression(int, int);
extern char no_pointer_scaling;
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_add[];
extern int __cdecl make_int_constant(int);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);

SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second)
{
  SdsExpression *byte_address;
  SdsExpression *byte_offset_sum;
  SdsExpression *byte_offset_sum_int;
  int pointee_size;
  SdsExpression *pointer_address;
  SdsExpression *pointer_offset_sum;
  SdsExpression *pointer_offset_sum_int;
  SdsExpression *converted_right;
  int scale_constant;
  SdsTypeHeader *offset_type;
  SdsExpression *swap_integer_left;
  SdsExpression *swap_left;
  SdsTypeHeader *byte_pointer_int_type;
  SdsTypeHeader *pointer_int_type;
  SdsTypeHeader result_type;
  SdsTypeHeader *right_type;
  SdsExpression *left_node;
  SdsExpression *converted_left;
  SdsExpression *right_node;

  left_node = (SdsExpression *)decay_operand(first);
  right_node = (SdsExpression *)decay_operand(second);
  result_type.kind_qualifiers = arithmetic_conversion_code(&left_node->type_header, &right_node->type_header);
  if ( result_type.kind_qualifiers )
  {
    result_type.derivation_count = 0;
    converted_left = backend_convert_expression_type(left_node, &result_type);
    converted_right = backend_convert_expression_type(right_node, &result_type);
    return make_binary_converted(EXPR_ADD, converted_left, converted_right);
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
      if ( CCM1Q_LOW_U8(right_type[1].derivation_index) == 12 )
        offset_type = (SdsTypeHeader *)size_type;
      else
        offset_type = byte_pointer_int_type;
      right_type = &right_node->type_header;
      copy_words8(right_node, offset_type);
      normalize_constant((SdsExpression *)right_type);
      if ( (left_node->opcode == EXPR_SYMBOL || left_node->opcode == EXPR_PC_RELATIVE_SYMBOL)
        && CCM1Q_LOW_U8(right_type[1].derivation_index) == 8
        && (*(unsigned short *)&right_type[1].kind_qualifiers & 8) == 0 )
      {
        left_node->high_word_or_right += right_node->value_or_left;
        copy_words8(left_node, &result_type);
        return left_node;
      }
      else if ( CCM1Q_LOW_U8(right_type[1].derivation_index) != 8
             || (*(unsigned short *)&right_type[1].kind_qualifiers & 8) != 0
             || right_type[3].derivation_table )
      {
        byte_address = convert_for_address(left_node, byte_pointer_int_type);
        byte_offset_sum = make_addition_expression(byte_address, right_node);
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
          right_node = (SdsExpression *)make_multiplication_expression((int)right_node, scale_constant);
        }
        right_type = &right_node->type_header;
        if ( (left_node->opcode == EXPR_SYMBOL || left_node->opcode == EXPR_PC_RELATIVE_SYMBOL)
          && CCM1Q_LOW_U8(right_type[1].derivation_index) == 8
          && (*(unsigned short *)&right_type[1].kind_qualifiers & 8) == 0 )
        {
          left_node->high_word_or_right += right_node->value_or_left;
          return left_node;
        }
        else
        {
          copy_words8(&result_type, left_node);
          pointer_address = convert_for_address(left_node, pointer_int_type);
          pointer_offset_sum = make_addition_expression(pointer_address, right_node);
          pointer_offset_sum_int = backend_convert_expression_type(pointer_offset_sum, pointer_int_type);
          return backend_convert_expression_type(pointer_offset_sum_int, &result_type);
        }
      }
      else
      {
        report_error_with_text(str_invalid_type_for, (int)str_op_add);
        return (SdsExpression *)make_int_constant(0);
      }
    }
  }
}
