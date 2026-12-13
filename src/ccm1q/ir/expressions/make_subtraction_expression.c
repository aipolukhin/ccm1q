/* Build subtraction. A difference between pointers is expressed in elements. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern void __cdecl normalize_constant(SdsExpression *node);
extern SdsExpression *__cdecl convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsTypeHeader *pointer_difference_type;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl make_typed_constant(int, unsigned int *);
extern int __cdecl make_division_expression(SdsExpression *node, SdsExpression *, int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_subtract_pointers_to_diff[];
extern int __cdecl make_int_constant(int);
extern unsigned int __cdecl types_assignable(SdsExpression *, SdsTypeHeader *, unsigned int);
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
extern unsigned int __cdecl make_negate(SdsExpression *node);
extern SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_for[];
extern char str_op_sub[];
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
SdsExpression *__cdecl make_subtraction_expression(SdsExpression *first, SdsExpression *second);

SdsExpression *__cdecl make_subtraction_expression(SdsExpression *first, SdsExpression *second)
{
  int element_size;
  SdsExpression *address_difference;
  SdsExpression *element_difference;
  SdsExpression *converted_right;
  SdsExpression *converted_left;
  SdsExpression *right_as_offset;
  SdsExpression *element_size_constant;
  SdsTypeHeader *difference_type;
  SdsExpression *negated_right;
  SdsTypeHeader *offset_int_type;
  SdsExpression *negated_offset;
  SdsTypeHeader *address_int_type;
  SdsTypeHeader pointee_or_common_type;
  SdsTypeHeader *right_type;
  SdsExpression *left_node;
  SdsExpression *left_address;
  SdsExpression *right_node;
  SdsExpression *right_address;

  left_node = (SdsExpression *)decay_operand(first);
  right_node = (SdsExpression *)decay_operand(second);
  right_type = &right_node->type_header;
  if ( header_is_pointer(&left_node->type_header) && header_is_pointer(right_type) )
  {
    if ( types_assignable(left_node, right_type, 0) )
    {
      address_int_type = integer_type_like(&left_node->type_header, 1);
      ccm_header_base_step(&left_node->type_header, &pointee_or_common_type);
      if ( (left_node->opcode == EXPR_SYMBOL || left_node->opcode == EXPR_PC_RELATIVE_SYMBOL)
        && (CCM1Q_LOW_U8(right_type[1].derivation_index) == 12 || CCM1Q_LOW_U8(right_type[1].derivation_index) == 13)
        && right_type[3].derivation_table == (SdsDerivationEntry *)left_node->value_or_left )
      {
        left_node->opcode = EXPR_CONSTANT;
        right_type = &right_node->type_header;
        right_node->opcode = EXPR_CONSTANT;
        left_node->value_or_left = left_node->high_word_or_right;
        left_node->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
        left_node->type_header.derivation_count = 0;
        normalize_constant(left_node);
        right_type[3].derivation_table = *(SdsDerivationEntry **)&right_type[4].kind_qualifiers;
        right_type->kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
        right_type->derivation_count = 0;
        normalize_constant((SdsExpression *)right_type);
      }
      left_address = convert_for_address(left_node, address_int_type);
      right_address = convert_for_address(right_node, address_int_type);
      difference_type = pointer_difference_type;
      element_size = backend_type_size_bytes(&pointee_or_common_type);
      element_size_constant = (SdsExpression *)make_typed_constant(element_size, address_int_type);
      address_difference = make_subtraction_expression(left_address, right_address);
      element_difference = (SdsExpression *)make_division_expression(address_difference, element_size_constant, 1);
      return backend_convert_expression_type(element_difference, difference_type);
    }
    else
    {
      ccm_raw_template_message(str_cannot_subtract_pointers_to_diff);
      return (SdsExpression *)make_int_constant(0);
    }
  }
  else
  {
    pointee_or_common_type.kind_qualifiers = arithmetic_conversion_code(&left_node->type_header, right_type);
    if ( pointee_or_common_type.kind_qualifiers )
    {
      pointee_or_common_type.derivation_count = 0;
      converted_right = backend_convert_expression_type(right_node, &pointee_or_common_type);
      negated_right = (SdsExpression *)make_negate(converted_right);
      converted_left = backend_convert_expression_type(left_node, &pointee_or_common_type);
      return make_addition_expression(converted_left, negated_right);
    }
    else if ( header_is_pointer(&left_node->type_header) && ccm_header_is_integer(right_type) )
    {
      offset_int_type = integer_type_like(&left_node->type_header, 1);
      right_as_offset = backend_convert_expression_type(right_node, offset_int_type);
      negated_offset = (SdsExpression *)make_negate(right_as_offset);
      return make_addition_expression(left_node, negated_offset);
    }
    else
    {
      report_error_with_text(str_invalid_type_for, (int)str_op_sub);
      return (SdsExpression *)make_int_constant(0);
    }
  }
}
