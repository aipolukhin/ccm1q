/* Updates the stored fields of a member pointer and builds the null-preserving or virtual-base conversion sequence. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);
extern SdsExpression *__cdecl cxx_stabilize_member_pointer_address(SdsExpression *address_expression, SdsExpression **sequence);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsTypeHeader *sizeof_result_type;
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern ccm1q_expression_view *__cdecl make_addition_expression(ccm1q_expression_view *first, ccm1q_expression_view *second);
extern void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl cxx_diagnose_virtual_member_pointer_conversion(SdsExpression *, SdsSymbol *, SdsSymbol *, SdsTypeHeader *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
SdsExpression *__cdecl cxx_build_member_pointer_conversion(SdsExpression *operand, SdsSymbol *source_class, SdsSymbol *target_class, unsigned int first_adjustment, unsigned int second_adjustment, int conversion_mode);

SdsExpression *__cdecl cxx_build_member_pointer_conversion(
        SdsExpression *operand,
        SdsSymbol *source_class,
        SdsSymbol *target_class,
        unsigned int first_adjustment,
        unsigned int second_adjustment,
        int conversion_mode)
{
  SdsExpression *adjustment_constant;
  SdsExpression *adjusted_value;
  SdsExpression *new_temporary;
  SdsExpression *temporary_copy;
  SdsExpression *operand_address_copy;
  SdsExpression *offset_argument_pair;
  SdsExpression *target_address_copy;
  SdsExpression *target_function_field;
  SdsExpression *target_function_lvalue;
  SdsExpression *target_address_for_first_field;
  SdsExpression *target_first_field;
  SdsExpression *operand_address_for_first_field;
  SdsExpression *source_first_field;
  SdsExpression *first_adjustment_constant;
  SdsExpression *adjusted_first_field;
  SdsExpression *target_address_for_second_field;
  SdsExpression *target_second_field;
  SdsExpression *operand_address_for_second_field;
  SdsExpression *source_second_field;
  SdsExpression *second_adjustment_constant;
  SdsExpression *store_second_field;
  SdsExpression *virtual_delta;
  SdsExpression *adjusted_second_field;
  SdsExpression *store_adjusted_second_field;
  SdsExpression *simple_adjustment_branch;
  SdsExpression *virtual_pointer_offset;
  SdsExpression *store_virtual_pointer_offset;
  SdsExpression *direct_conversion_sequence;
  SdsExpression *copy_second_field;
  SdsExpression *helper_conversion_sequence;
  SdsExpression *helper_conversion_result;
  SdsExpression *virtual_adjustment_branch;
  SdsExpression *store_source_field;
  SdsExpression *helper_result;
  SdsExpression *result_value;
  SdsExpression *conditional_helper_result;
  unsigned int target_first_offset;
  unsigned int operand_first_offset;
  unsigned int target_second_offset;
  unsigned int operand_second_offset;
  SdsExpression *source_function_value;
  SdsTypeHeader *target_first_type;
  SdsTypeHeader *source_first_type;
  SdsTypeHeader *target_second_type;
  SdsTypeHeader *source_second_type;
  SdsExpression *first_field_assignment;
  SdsExpression *direct_conversion_result;
  SdsTypeHeader *storage_type;
  SdsExpression *sequence;
  unsigned int *operand_address;
  SdsExpression *target_lvalue;
  SdsExpression *store_first_field;
  unsigned int byte_offset;
  unsigned int *temporary_address;
  SdsTypeHeader field_pointer_type;
  SdsExpression *virtual_index_test;
  unsigned int *storage_fields;
  SdsExpression *source_field_value;
  SdsTypeHeader pointee_type;
  SdsExpression *temporary;
  SdsExpression *untyped_operand;
  SdsExpression *simple_assignment;

  ccm_header_base_step(&operand->type_header, &pointee_type);
  if ( conversion_mode || second_adjustment || header_is_function(&pointee_type) || (((const SdsTypeDescriptor *)target_class)->pointer_storage_flags & 4) != 0 )
  {
    if ( header_is_function(&pointee_type) )
    {
      storage_type = &cxx_member_function_pointer_virtual_base_type;
      new_temporary = make_temporary(&cxx_member_function_pointer_virtual_base_type);
    }
    else
    {
      storage_type = &cxx_member_data_pointer_virtual_base_type;
      new_temporary = make_temporary(&cxx_member_data_pointer_virtual_base_type);
    }
    temporary = new_temporary;
    temporary_copy = copy_expression_tree(new_temporary);
    temporary_address = make_address_of_function((int)temporary_copy);
    operand_address = cxx_member_address(operand);
    sequence = 0;
    cxx_stabilize_member_pointer_address((SdsExpression *)operand_address, &sequence);
    cxx_stabilize_member_pointer_address((SdsExpression *)temporary_address, &sequence);
    storage_fields = (unsigned int *)ccm_function_descriptor(storage_type);
    if ( header_is_function(&pointee_type) )
    {
      make_pointer_type(&pointee_type, &field_pointer_type);
      operand_address_copy = cxx_copy_stable_object_expression(operand_address);
      offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(operand_address_copy, 0, &field_pointer_type);
      source_function_value = make_indirection(offset_argument_pair);
      target_address_copy = cxx_copy_stable_object_expression(temporary_address);
      target_function_field = (SdsExpression *)cxx_make_offset_argument_pair(target_address_copy, 0, &field_pointer_type);
      target_function_lvalue = make_indirection(target_function_field);
      sequence = make_assignment(EXPR_ASSIGN, target_function_lvalue, source_function_value);
      storage_fields = (unsigned int *)*storage_fields;
    }
    storage_fields = (unsigned int *)*storage_fields;
    byte_offset = storage_fields[1];
    target_first_type = sizeof_result_type;
    target_first_offset = byte_offset;
    target_address_for_first_field = cxx_copy_stable_object_expression(temporary_address);
    target_first_field = (SdsExpression *)cxx_make_offset_argument_pair(target_address_for_first_field, target_first_offset, target_first_type);
    target_lvalue = make_indirection(target_first_field);
    source_first_type = sizeof_result_type;
    operand_first_offset = byte_offset;
    operand_address_for_first_field = cxx_copy_stable_object_expression(operand_address);
    source_first_field = (SdsExpression *)cxx_make_offset_argument_pair(operand_address_for_first_field, operand_first_offset, source_first_type);
    source_field_value = make_indirection(source_first_field);
    first_adjustment_constant = make_typed_constant(first_adjustment, sizeof_result_type);
    adjusted_first_field = (SdsExpression *)make_addition_expression((ccm1q_expression_view *)source_field_value, (ccm1q_expression_view *)first_adjustment_constant);
    store_first_field = make_assignment(EXPR_ASSIGN, target_lvalue, adjusted_first_field);
    storage_fields = (unsigned int *)*storage_fields;
    byte_offset = storage_fields[1];
    target_second_type = sizeof_result_type;
    target_second_offset = byte_offset;
    target_address_for_second_field = cxx_copy_stable_object_expression(temporary_address);
    target_second_field = (SdsExpression *)cxx_make_offset_argument_pair(target_address_for_second_field, target_second_offset, target_second_type);
    target_lvalue = make_indirection(target_second_field);
    if ( conversion_mode )
    {
      source_second_type = sizeof_result_type;
      operand_second_offset = byte_offset;
      operand_address_for_second_field = cxx_copy_stable_object_expression(operand_address);
      source_second_field = (SdsExpression *)cxx_make_offset_argument_pair(operand_address_for_second_field, operand_second_offset, source_second_type);
      source_field_value = make_indirection(source_second_field);
    }
    /* The conversion mode controls the stored virtual-base adjustment. */
    switch ( conversion_mode )
    {
      case 0:
        append_expression_sequence(&sequence, store_first_field);
        second_adjustment_constant = make_typed_constant(second_adjustment, sizeof_result_type);
        store_second_field = make_assignment(EXPR_ASSIGN, target_lvalue, second_adjustment_constant);
        append_expression_sequence(&sequence, store_second_field);
        break;
      case 1:
        virtual_index_test = copy_expression_tree(source_field_value);
        first_field_assignment = store_first_field;
        virtual_delta = make_typed_constant(second_adjustment, sizeof_result_type);
        adjusted_second_field = (SdsExpression *)make_addition_expression((ccm1q_expression_view *)source_field_value, (ccm1q_expression_view *)virtual_delta);
        store_adjusted_second_field = make_assignment(EXPR_ASSIGN, target_lvalue, adjusted_second_field);
        simple_adjustment_branch = make_conditional(virtual_index_test, store_adjusted_second_field, first_field_assignment);
        append_expression_sequence(&sequence, simple_adjustment_branch);
        break;
      case 2:
        virtual_index_test = copy_expression_tree(source_field_value);
        virtual_pointer_offset = make_typed_constant(second_adjustment, sizeof_result_type);
        store_virtual_pointer_offset = make_assignment(EXPR_ASSIGN, target_lvalue, virtual_pointer_offset);
        direct_conversion_sequence = make_comma_expression(EXPR_COMMA, store_first_field, store_virtual_pointer_offset);
        direct_conversion_result = backend_convert_expression_type(direct_conversion_sequence, storage_type);
        conditional_helper_result = (SdsExpression *)cxx_diagnose_virtual_member_pointer_conversion(temporary, source_class, target_class, storage_type);
        copy_second_field = make_assignment(EXPR_ASSIGN, target_lvalue, source_field_value);
        helper_conversion_sequence = make_comma_expression(EXPR_COMMA, copy_second_field, conditional_helper_result);
        helper_conversion_result = backend_convert_expression_type(helper_conversion_sequence, storage_type);
        virtual_adjustment_branch = make_conditional(virtual_index_test, helper_conversion_result, direct_conversion_result);
        append_expression_sequence(&sequence, virtual_adjustment_branch);
        break;
      case 3:
        store_source_field = make_assignment(EXPR_ASSIGN, target_lvalue, source_field_value);
        append_expression_sequence(&sequence, store_source_field);
        helper_result = (SdsExpression *)cxx_diagnose_virtual_member_pointer_conversion(temporary, source_class, target_class, storage_type);
        append_expression_sequence(&sequence, helper_result);
        break;
      default:
        break;
    }
    result_value = copy_expression_tree(temporary);
    return make_comma_expression(EXPR_COMMA, sequence, result_value);
  }
  else
  {
    temporary = make_temporary(sizeof_result_type);
    copy_words8(&field_pointer_type, operand);
    untyped_operand = backend_copy_expression_node(operand);
    copy_words8(untyped_operand, sizeof_result_type);
    adjustment_constant = make_typed_constant(first_adjustment, sizeof_result_type);
    adjusted_value = (SdsExpression *)make_addition_expression((ccm1q_expression_view *)untyped_operand, (ccm1q_expression_view *)adjustment_constant);
    simple_assignment = make_assignment(EXPR_ASSIGN, temporary, adjusted_value);
    temporary = copy_expression_tree(temporary);
    copy_words8(temporary, &field_pointer_type);
    return make_comma_expression(EXPR_COMMA, simple_assignment, temporary);
  }
}
