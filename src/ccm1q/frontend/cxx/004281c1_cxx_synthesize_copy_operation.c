/* 004281c1 cxx_synthesize_copy_operation (READ: IDA. Builds memberwise construction or assignment through bases and data members, including virtual base handling.) */
#include "ccm1q_raw.h"
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_can_t_generate_for_const[] __asm__("s_can't_generate_%s_for_const_'%s'_004a5074");
extern char str_assignment_operator[] __asm__("s_assignment_operator_004a504c");
extern char str_copy_constructor[] __asm__("s_copy_constructor_004a5060");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl cxx_subobjects_can_copy_const(SdsNominalRecordCandidate *a1, int a2) __asm__("FUN_0041dff3");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern _DWORD __cdecl cxx_allocate_single_object(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00460684");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern _DWORD __cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *) __asm__("FUN_0042bf78");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate *__cdecl cxx_append_virtual_base_initializers(int a1, int a2, SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *a4, int a5) __asm__("FUN_0041e109");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern _DWORD __cdecl cxx_build_subobject_copy(SdsTypeHeaderCandidate *source, SdsNodeCandidate *first, SdsNominalRecordCandidate *, SdsNominalRecordCandidate *base_record, _DWORD, int) __asm__("FUN_00428896");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **, SdsNodeCandidate *) __asm__("FUN_0042bee5");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNodeCandidate *__cdecl cxx_build_vtable_initializers(SdsNominalRecordCandidate *, SdsNodeCandidate *) __asm__("FUN_0048cfb8");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int ccm1q_ref_004bdc44 __asm__("DAT_004bdc44");
extern char str_can_t_generate_for_member[] __asm__("s_can't_generate_%s_for_member_'%s_004a50c8");
extern char str_assignment_operator_004a50a0[] __asm__("s_assignment_operator_004a50a0");
extern char str_copy_constructor_004a50b4[] __asm__("s_copy_constructor_004a50b4");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type) __asm__("FUN_0042f697");
extern _DWORD __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");
extern _DWORD __cdecl cxx_reference_to_pointer_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042fe27");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern int __cdecl check_const_assignments(int) __asm__("FUN_00406bf0");
extern BOOL __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
extern _DWORD __cdecl cxx_build_reference_member_copy(SdsTypeHeaderCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_0042c414");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
SdsNodeCandidate *__cdecl cxx_synthesize_copy_operation(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object, int copy_flags, int assignment_operation) __asm__("FUN_004281c1");

SdsNodeCandidate *__cdecl cxx_synthesize_copy_operation(
        SdsNominalRecordCandidate *descriptor,
        SdsNodeCandidate *destination_object,
        SdsNodeCandidate *source_object,
        int copy_flags,
        int assignment_operation)
{
  char *class_name;
  SdsNodeCandidate *allocation_destination;
  SdsNodeCandidate *stabilize_destination_copy;
  SdsNodeCandidate *stabilize_source_copy;
  SdsNodeCandidate *stable_destination;
  int source_address;
  SdsNodeCandidate *stable_source_address;
  SdsNodeCandidate *destination_member;
  SdsNodeCandidate *member_assignment;
  SdsNodeCandidate *constructed_destination;
  SdsNodeCandidate *converted_copy_sequence;
  unsigned int member_byte_offset;
  SdsNodeCandidate *allocated_address;
  SdsNodeCandidate *source_operand_address;
  SdsNodeCandidate *source_member_value;
  SdsNodeCandidate *allocation_failure_value;
  SdsNodeCandidate *node;
  SdsNodeCandidate *destination_temporary;
  SdsNodeCandidate *source_address_temporary;
  SdsNodeCandidate *virtual_base_copy;
  SdsNodeCandidate *base_copy;
  SdsNodeCandidate *vtable_initializers;
  SdsNodeCandidate *member_copy;
  SdsNodeCandidate *source_member_address;
  SdsNodeCandidate *reference_member_copy;
  SdsTypeHeaderCandidate source;
  SdsTypeHeaderCandidate target_type;
  SdsNodeCandidate *offset_argument_pair;
  SdsTypeHeaderCandidate type;
  SdsNodeCandidate *allocation_assignment;
  SdsNominalRecordCandidate *member;
  SdsNodeCandidate *copy_sequence;
  SdsNodeCandidate *stabilize_source;
  SdsNodeCandidate *stabilize_destination;
  SdsNominalRecordCandidate *cursor;

  allocation_assignment = nullptr;
  stabilize_destination = nullptr;
  stabilize_source = nullptr;
  if ( ccm_qualifier_test(&source_object->type_header, 0x40u, 1u) && !copy_flags && !cxx_subobjects_can_copy_const(descriptor, assignment_operation) )
  {
    class_name = cxx_class_name_text(descriptor);
    report_error_with_two_texts(str_can_t_generate_for_const, (int)&str_assignment_operator[(str_copy_constructor - str_assignment_operator) & ((assignment_operation != 0) - 1)], (int)class_name);
  }
  if ( !destination_object )
  {
    make_tagged_type((int)&source, (int)descriptor);
    node = (SdsNodeCandidate *)cxx_allocate_single_object(&source);
    if ( node )
    {
      make_pointer_type(&source, &target_type);
      destination_object = make_temporary(&target_type);
      allocated_address = backend_convert_expression_type(node, &target_type);
      allocation_destination = (SdsNodeCandidate *)cxx_copy_stable_object_expression(destination_object);
      allocation_assignment = make_assignment(51, allocation_destination, allocated_address);
    }
  }
  if ( has_side_effects((int)destination_object) )
  {
    destination_temporary = make_temporary(&destination_object->type_header);
    stabilize_destination_copy = copy_expression_tree(destination_temporary);
    stabilize_destination = make_assignment(51, stabilize_destination_copy, destination_object);
    destination_object = destination_temporary;
  }
  if ( has_side_effects((int)source_object) )
  {
    make_pointer_type(&source_object->type_header, &source);
    source_address_temporary = make_temporary(&source);
    source_operand_address = (SdsNodeCandidate *)cxx_member_address((SdsNodeCandidate *)&source_object->type_header);
    stabilize_source_copy = copy_expression_tree(source_address_temporary);
    stabilize_source = make_assignment(51, stabilize_source_copy, source_operand_address);
    source_object = make_indirection(source_address_temporary);
  }
  copy_sequence = nullptr;
  if ( !copy_flags )
  {
    cursor = cxx_find_virtual_base_list(descriptor);
    if ( cursor )
    {
      if ( !assignment_operation )
        cxx_append_virtual_base_initializers((int)&copy_sequence, (int)destination_object, descriptor, descriptor, 0);
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor || cursor->record_class_14 != 98 )
          break;
        if ( !lib_strcmp(cursor->name_prefix_30, str_vbas) )
        {
          virtual_base_copy = (SdsNodeCandidate *)cxx_build_subobject_copy(&destination_object->type_header, source_object, cursor, nullptr, 1, assignment_operation);
          append_expression_sequence((SdsNodeCandidate **)&copy_sequence, (SdsNodeCandidate *)virtual_base_copy);
        }
      }
    }
  }
  cursor = descriptor;
  while ( 1 )
  {
    cursor = next_base_class_record(cursor);
    if ( !cursor )
      break;
    if ( (cursor->flags_08 & 0x2000000) == 0 )
    {
      base_copy = (SdsNodeCandidate *)cxx_build_subobject_copy(&destination_object->type_header, source_object, 0, cursor, 1, assignment_operation);
      append_expression_sequence((SdsNodeCandidate **)&copy_sequence, (SdsNodeCandidate *)base_copy);
    }
  }
  if ( !assignment_operation )
  {
    vtable_initializers = cxx_build_vtable_initializers(descriptor, destination_object);
    append_expression_sequence((SdsNodeCandidate **)&copy_sequence, (SdsNodeCandidate *)vtable_initializers);
  }
  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class_14 != 98 || !lib_strcmp(member->name_prefix_30, str_vbst) )
      break;
    if ( (member->flags_08 & 0x2002000) == 0 && !header_is_function(&member->type_header_18) && member->name_prefix_30[0] != 58 )
    {
      copy_words8(&type, &member->type_header_18.kind_qualifiers);
      if ( ccm_qualifier_test(&type, 0x40u, 1u) )
      {
        if ( ccm1q_ref_004bdc44 )
          ccm1q_ref_004bdc44 = 2;
        else
          report_error_with_two_texts(
            str_can_t_generate_for_member,
            (int)&str_assignment_operator_004a50a0[(str_copy_constructor_004a50b4 - str_assignment_operator_004a50a0) & ((assignment_operation != 0) - 1)],
            (int)member->name_prefix_30);
      }
      else
      {
        member_copy = nullptr;
        if ( cxx_is_constructed_aggregate(&type) || cxx_is_array_of_constructed_type(&type) )
          member_copy = (SdsNodeCandidate *)cxx_build_subobject_copy(&destination_object->type_header, source_object, cursor, nullptr, 0, assignment_operation);
        if ( member_copy )
        {
LABEL_48:
          append_expression_sequence((SdsNodeCandidate **)&copy_sequence, (SdsNodeCandidate *)member_copy);
        }
        else
        {
          if ( derivation_has_kind8(&type) )
            cxx_reference_to_pointer_type(&type, &type);
          member_byte_offset = *(_DWORD *)&member->flags_04;
          stable_destination = (SdsNodeCandidate *)cxx_copy_stable_object_expression(destination_object);
          offset_argument_pair = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_destination, member_byte_offset, &type);
          source_address = (int)cxx_member_address((SdsNodeCandidate *)&source_object->type_header);
          stable_source_address = (SdsNodeCandidate *)cxx_copy_stable_object_expression(source_address);
          source_member_address = (SdsNodeCandidate *)cxx_make_offset_argument_pair(stable_source_address, *(_DWORD *)&cursor->flags_04, &type);
          if ( !type_base_code_is_768(&cursor->type_header_18) )
          {
            source_member_value = make_indirection(source_member_address);
            destination_member = make_indirection(offset_argument_pair);
            member_assignment = make_assignment(51, destination_member, source_member_value);
            member_copy = (SdsNodeCandidate *)check_const_assignments((int)member_assignment);
            goto LABEL_48;
          }
          reference_member_copy = (SdsNodeCandidate *)cxx_build_reference_member_copy(&cursor->type_header_18, offset_argument_pair, source_member_address);
          append_expression_sequence((SdsNodeCandidate **)&copy_sequence, (SdsNodeCandidate *)reference_member_copy);
        }
      }
    }
  }
  if ( allocation_assignment )
  {
    if ( copy_sequence )
    {
      if ( stabilize_source )
        copy_sequence = ccm1q_construct_49_50(49, stabilize_source, copy_sequence);
      if ( stabilize_destination )
        copy_sequence = ccm1q_construct_49_50(49, stabilize_destination, copy_sequence);
      constructed_destination = (SdsNodeCandidate *)cxx_copy_stable_object_expression(destination_object);
      copy_sequence = ccm1q_construct_49_50(49, copy_sequence, constructed_destination);
      allocation_failure_value = (SdsNodeCandidate *)cxx_copy_stable_object_expression(destination_object);
      converted_copy_sequence = backend_convert_expression_type(copy_sequence, &target_type);
      return make_conditional(allocation_assignment, converted_copy_sequence, allocation_failure_value);
    }
    else
    {
      return allocation_assignment;
    }
  }
  else if ( copy_sequence )
  {
    if ( stabilize_source )
      copy_sequence = ccm1q_construct_49_50(49, stabilize_source, copy_sequence);
    if ( stabilize_destination )
      return ccm1q_construct_49_50(49, stabilize_destination, copy_sequence);
  }
  return copy_sequence;
}
