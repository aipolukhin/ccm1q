/* 0045db35 cxx_build_member_pointer_conversion (READ: IDA. Updates the stored fields of a member pointer and builds the null-preserving or virtual-base conversion sequence.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");
extern SdsNodeCandidate *__cdecl cxx_stabilize_member_pointer_address(SdsNodeCandidate *address_expression, SdsNodeCandidate **sequence) __asm__("FUN_0045c910");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern ccm1q_node_candidate *__cdecl ccm1q_construct_72(ccm1q_node_candidate *first, ccm1q_node_candidate *second) __asm__("FUN_0040d422");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl cxx_diagnose_virtual_member_pointer_conversion(SdsNodeCandidate *, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0045e03f");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
SdsNodeCandidate *__cdecl cxx_build_member_pointer_conversion(SdsNodeCandidate *operand, SdsNominalRecordCandidate *source_class, SdsNominalRecordCandidate *target_class, unsigned int first_adjustment, unsigned int second_adjustment, int conversion_mode) __asm__("FUN_0045db35");

SdsNodeCandidate *__cdecl cxx_build_member_pointer_conversion(
        SdsNodeCandidate *operand,
        SdsNominalRecordCandidate *source_class,
        SdsNominalRecordCandidate *target_class,
        unsigned int first_adjustment,
        unsigned int second_adjustment,
        int conversion_mode)
{
  SdsNodeCandidate *adjustment_constant;
  SdsNodeCandidate *adjusted_value;
  SdsNodeCandidate *new_temporary;
  SdsNodeCandidate *temporary_copy;
  SdsNodeCandidate *operand_address_copy;
  SdsNodeCandidate *offset_argument_pair;
  SdsNodeCandidate *target_address_copy;
  SdsNodeCandidate *target_function_field;
  SdsNodeCandidate *target_function_lvalue;
  SdsNodeCandidate *target_address_for_first_field;
  SdsNodeCandidate *target_first_field;
  SdsNodeCandidate *operand_address_for_first_field;
  SdsNodeCandidate *source_first_field;
  SdsNodeCandidate *first_adjustment_constant;
  SdsNodeCandidate *adjusted_first_field;
  SdsNodeCandidate *target_address_for_second_field;
  SdsNodeCandidate *target_second_field;
  SdsNodeCandidate *operand_address_for_second_field;
  SdsNodeCandidate *source_second_field;
  SdsNodeCandidate *second_adjustment_constant;
  SdsNodeCandidate *store_second_field;
  SdsNodeCandidate *virtual_delta;
  SdsNodeCandidate *adjusted_second_field;
  SdsNodeCandidate *store_adjusted_second_field;
  SdsNodeCandidate *simple_adjustment_branch;
  SdsNodeCandidate *virtual_pointer_offset;
  SdsNodeCandidate *store_virtual_pointer_offset;
  SdsNodeCandidate *direct_conversion_sequence;
  SdsNodeCandidate *copy_second_field;
  SdsNodeCandidate *helper_conversion_sequence;
  SdsNodeCandidate *helper_conversion_result;
  SdsNodeCandidate *virtual_adjustment_branch;
  SdsNodeCandidate *store_source_field;
  SdsNodeCandidate *helper_result;
  SdsNodeCandidate *result_value;
  SdsNodeCandidate *conditional_helper_result;
  unsigned int target_first_offset;
  unsigned int operand_first_offset;
  unsigned int target_second_offset;
  unsigned int operand_second_offset;
  SdsNodeCandidate *source_function_value;
  SdsTypeHeaderCandidate *target_first_type;
  SdsTypeHeaderCandidate *source_first_type;
  SdsTypeHeaderCandidate *target_second_type;
  SdsTypeHeaderCandidate *source_second_type;
  SdsNodeCandidate *first_field_assignment;
  SdsNodeCandidate *direct_conversion_result;
  SdsTypeHeaderCandidate *storage_type;
  SdsNodeCandidate *sequence;
  _DWORD *operand_address;
  SdsNodeCandidate *target_lvalue;
  SdsNodeCandidate *store_first_field;
  unsigned int byte_offset;
  _DWORD *temporary_address;
  SdsTypeHeaderCandidate field_pointer_type;
  SdsNodeCandidate *virtual_index_test;
  _DWORD *storage_fields;
  SdsNodeCandidate *source_field_value;
  SdsTypeHeaderCandidate pointee_type;
  SdsNodeCandidate *temporary;
  SdsNodeCandidate *untyped_operand;
  SdsNodeCandidate *simple_assignment;

  ccm_header_base_step(&operand->type_header, &pointee_type);
  if ( conversion_mode || second_adjustment || header_is_function(&pointee_type) || (((const SdsTypeDescriptorCandidate *)target_class)->pointer_storage_flags_0b & 4) != 0 )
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
    sequence = nullptr;
    cxx_stabilize_member_pointer_address((SdsNodeCandidate *)operand_address, &sequence);
    cxx_stabilize_member_pointer_address((SdsNodeCandidate *)temporary_address, &sequence);
    storage_fields = (_DWORD *)ccm_function_descriptor(storage_type);
    if ( header_is_function(&pointee_type) )
    {
      make_pointer_type(&pointee_type, &field_pointer_type);
      operand_address_copy = cxx_copy_stable_object_expression(operand_address);
      offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(operand_address_copy, 0, &field_pointer_type);
      source_function_value = make_indirection(offset_argument_pair);
      target_address_copy = cxx_copy_stable_object_expression(temporary_address);
      target_function_field = (SdsNodeCandidate *)cxx_make_offset_argument_pair(target_address_copy, 0, &field_pointer_type);
      target_function_lvalue = make_indirection(target_function_field);
      sequence = make_assignment(51, target_function_lvalue, source_function_value);
      storage_fields = (_DWORD *)*storage_fields;
    }
    storage_fields = (_DWORD *)*storage_fields;
    byte_offset = storage_fields[1];
    target_first_type = sizeof_result_type;
    target_first_offset = byte_offset;
    target_address_for_first_field = cxx_copy_stable_object_expression(temporary_address);
    target_first_field = (SdsNodeCandidate *)cxx_make_offset_argument_pair(target_address_for_first_field, target_first_offset, target_first_type);
    target_lvalue = make_indirection(target_first_field);
    source_first_type = sizeof_result_type;
    operand_first_offset = byte_offset;
    operand_address_for_first_field = cxx_copy_stable_object_expression(operand_address);
    source_first_field = (SdsNodeCandidate *)cxx_make_offset_argument_pair(operand_address_for_first_field, operand_first_offset, source_first_type);
    source_field_value = make_indirection(source_first_field);
    first_adjustment_constant = make_typed_constant(first_adjustment, sizeof_result_type);
    adjusted_first_field = (SdsNodeCandidate *)ccm1q_construct_72((ccm1q_node_candidate *)source_field_value, (ccm1q_node_candidate *)first_adjustment_constant);
    store_first_field = make_assignment(51, target_lvalue, adjusted_first_field);
    storage_fields = (_DWORD *)*storage_fields;
    byte_offset = storage_fields[1];
    target_second_type = sizeof_result_type;
    target_second_offset = byte_offset;
    target_address_for_second_field = cxx_copy_stable_object_expression(temporary_address);
    target_second_field = (SdsNodeCandidate *)cxx_make_offset_argument_pair(target_address_for_second_field, target_second_offset, target_second_type);
    target_lvalue = make_indirection(target_second_field);
    if ( conversion_mode )
    {
      source_second_type = sizeof_result_type;
      operand_second_offset = byte_offset;
      operand_address_for_second_field = cxx_copy_stable_object_expression(operand_address);
      source_second_field = (SdsNodeCandidate *)cxx_make_offset_argument_pair(operand_address_for_second_field, operand_second_offset, source_second_type);
      source_field_value = make_indirection(source_second_field);
    }
    /* The conversion mode controls the stored virtual-base adjustment. */
    switch ( conversion_mode )
    {
      case 0:
        append_expression_sequence(&sequence, store_first_field);
        second_adjustment_constant = make_typed_constant(second_adjustment, sizeof_result_type);
        store_second_field = make_assignment(51, target_lvalue, second_adjustment_constant);
        append_expression_sequence(&sequence, store_second_field);
        break;
      case 1:
        virtual_index_test = copy_expression_tree(source_field_value);
        first_field_assignment = store_first_field;
        virtual_delta = make_typed_constant(second_adjustment, sizeof_result_type);
        adjusted_second_field = (SdsNodeCandidate *)ccm1q_construct_72((ccm1q_node_candidate *)source_field_value, (ccm1q_node_candidate *)virtual_delta);
        store_adjusted_second_field = make_assignment(51, target_lvalue, adjusted_second_field);
        simple_adjustment_branch = make_conditional(virtual_index_test, store_adjusted_second_field, first_field_assignment);
        append_expression_sequence(&sequence, simple_adjustment_branch);
        break;
      case 2:
        virtual_index_test = copy_expression_tree(source_field_value);
        virtual_pointer_offset = make_typed_constant(second_adjustment, sizeof_result_type);
        store_virtual_pointer_offset = make_assignment(51, target_lvalue, virtual_pointer_offset);
        direct_conversion_sequence = ccm1q_construct_49_50(49, store_first_field, store_virtual_pointer_offset);
        direct_conversion_result = backend_convert_expression_type(direct_conversion_sequence, storage_type);
        conditional_helper_result = (SdsNodeCandidate *)cxx_diagnose_virtual_member_pointer_conversion(temporary, source_class, target_class, storage_type);
        copy_second_field = make_assignment(51, target_lvalue, source_field_value);
        helper_conversion_sequence = ccm1q_construct_49_50(49, copy_second_field, conditional_helper_result);
        helper_conversion_result = backend_convert_expression_type(helper_conversion_sequence, storage_type);
        virtual_adjustment_branch = make_conditional(virtual_index_test, helper_conversion_result, direct_conversion_result);
        append_expression_sequence(&sequence, virtual_adjustment_branch);
        break;
      case 3:
        store_source_field = make_assignment(51, target_lvalue, source_field_value);
        append_expression_sequence(&sequence, store_source_field);
        helper_result = (SdsNodeCandidate *)cxx_diagnose_virtual_member_pointer_conversion(temporary, source_class, target_class, storage_type);
        append_expression_sequence(&sequence, helper_result);
        break;
      default:
        break;
    }
    result_value = copy_expression_tree(temporary);
    return ccm1q_construct_49_50(49, sequence, result_value);
  }
  else
  {
    temporary = make_temporary(sizeof_result_type);
    copy_words8(&field_pointer_type, operand);
    untyped_operand = backend_copy_expression_node(operand);
    copy_words8(untyped_operand, sizeof_result_type);
    adjustment_constant = make_typed_constant(first_adjustment, sizeof_result_type);
    adjusted_value = (SdsNodeCandidate *)ccm1q_construct_72((ccm1q_node_candidate *)untyped_operand, (ccm1q_node_candidate *)adjustment_constant);
    simple_assignment = make_assignment(51, temporary, adjusted_value);
    temporary = copy_expression_tree(temporary);
    copy_words8(temporary, &field_pointer_type);
    return ccm1q_construct_49_50(49, simple_assignment, temporary);
  }
}
