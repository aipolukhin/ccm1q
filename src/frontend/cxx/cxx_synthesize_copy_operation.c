/* Builds memberwise construction or assignment through bases and data members, including virtual base handling. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_can_t_generate_for_const[];
extern char str_assignment_operator[];
extern char str_copy_constructor[];
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int __cdecl cxx_subobjects_can_copy_const(SdsSymbol *, int);
extern int __cdecl make_tagged_type(int, int);
extern unsigned int __cdecl cxx_allocate_single_object(SdsTypeHeader *type_header);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int __cdecl cxx_copy_stable_object_expression(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern int __cdecl has_side_effects(int);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_append_virtual_base_initializers(int, int, SdsSymbol *descriptor, SdsSymbol *, int);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl cxx_build_subobject_copy(SdsTypeHeader *source, SdsExpression *first, SdsSymbol *, SdsSymbol *base_record, unsigned int, int);
extern void __cdecl append_expression_sequence(SdsExpression **, SdsExpression *);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_vbas[];
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsExpression *__cdecl cxx_build_vtable_initializers(SdsSymbol *, SdsExpression *);
extern char str_vbst[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int copy_operation_synthesis_state;
extern char str_can_t_generate_for_member[];
extern char str_assignment_operator_2[];
extern char str_copy_constructor_2[];
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type);
extern unsigned int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);
extern unsigned int __cdecl cxx_reference_to_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern int __cdecl check_const_assignments(int);
extern int __cdecl base_type_is_array(SdsTypeHeader *);
extern unsigned int __cdecl cxx_build_reference_member_copy(SdsTypeHeader *, SdsExpression *node, SdsExpression *);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
SdsExpression *__cdecl cxx_synthesize_copy_operation(SdsSymbol *descriptor, SdsExpression *destination_object, SdsExpression *source_object, int copy_flags, int assignment_operation);

SdsExpression *__cdecl cxx_synthesize_copy_operation(
        SdsSymbol *descriptor,
        SdsExpression *destination_object,
        SdsExpression *source_object,
        int copy_flags,
        int assignment_operation)
{
  char *class_name;
  SdsExpression *allocation_destination;
  SdsExpression *stabilize_destination_copy;
  SdsExpression *stabilize_source_copy;
  SdsExpression *stable_destination;
  int source_address;
  SdsExpression *stable_source_address;
  SdsExpression *destination_member;
  SdsExpression *member_assignment;
  SdsExpression *constructed_destination;
  SdsExpression *converted_copy_sequence;
  unsigned int member_byte_offset;
  SdsExpression *allocated_address;
  SdsExpression *source_operand_address;
  SdsExpression *source_member_value;
  SdsExpression *allocation_failure_value;
  SdsExpression *node;
  SdsExpression *destination_temporary;
  SdsExpression *source_address_temporary;
  SdsExpression *virtual_base_copy;
  SdsExpression *base_copy;
  SdsExpression *vtable_initializers;
  SdsExpression *member_copy;
  SdsExpression *source_member_address;
  SdsExpression *reference_member_copy;
  SdsTypeHeader source;
  SdsTypeHeader target_type;
  SdsExpression *offset_argument_pair;
  SdsTypeHeader type;
  SdsExpression *allocation_assignment;
  SdsSymbol *member;
  SdsExpression *copy_sequence;
  SdsExpression *stabilize_source;
  SdsExpression *stabilize_destination;
  SdsSymbol *cursor;

  allocation_assignment = 0;
  stabilize_destination = 0;
  stabilize_source = 0;
  if ( ccm_qualifier_test(&source_object->type_header, 0x40u, 1u) && !copy_flags && !cxx_subobjects_can_copy_const(descriptor, assignment_operation) )
  {
    class_name = cxx_class_name_text(descriptor);
    report_error_with_two_texts(str_can_t_generate_for_const, (int)&str_assignment_operator[(str_copy_constructor - str_assignment_operator) & ((assignment_operation != 0) - 1)], (int)class_name);
  }
  if ( !destination_object )
  {
    make_tagged_type((int)&source, (int)descriptor);
    node = (SdsExpression *)cxx_allocate_single_object(&source);
    if ( node )
    {
      make_pointer_type(&source, &target_type);
      destination_object = make_temporary(&target_type);
      allocated_address = backend_convert_expression_type(node, &target_type);
      allocation_destination = (SdsExpression *)cxx_copy_stable_object_expression(destination_object);
      allocation_assignment = make_assignment(EXPR_ASSIGN, allocation_destination, allocated_address);
    }
  }
  if ( has_side_effects((int)destination_object) )
  {
    destination_temporary = make_temporary(&destination_object->type_header);
    stabilize_destination_copy = copy_expression_tree(destination_temporary);
    stabilize_destination = make_assignment(EXPR_ASSIGN, stabilize_destination_copy, destination_object);
    destination_object = destination_temporary;
  }
  if ( has_side_effects((int)source_object) )
  {
    make_pointer_type(&source_object->type_header, &source);
    source_address_temporary = make_temporary(&source);
    source_operand_address = (SdsExpression *)cxx_member_address((SdsExpression *)&source_object->type_header);
    stabilize_source_copy = copy_expression_tree(source_address_temporary);
    stabilize_source = make_assignment(EXPR_ASSIGN, stabilize_source_copy, source_operand_address);
    source_object = make_indirection(source_address_temporary);
  }
  copy_sequence = 0;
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
        if ( !cursor || cursor->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( !lib_strcmp(cursor->name, str_vbas) )
        {
          virtual_base_copy = (SdsExpression *)cxx_build_subobject_copy(&destination_object->type_header, source_object, cursor, 0, 1, assignment_operation);
          append_expression_sequence((SdsExpression **)&copy_sequence, (SdsExpression *)virtual_base_copy);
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
    if ( (cursor->flags & 0x2000000) == 0 )
    {
      base_copy = (SdsExpression *)cxx_build_subobject_copy(&destination_object->type_header, source_object, 0, cursor, 1, assignment_operation);
      append_expression_sequence((SdsExpression **)&copy_sequence, (SdsExpression *)base_copy);
    }
  }
  if ( !assignment_operation )
  {
    vtable_initializers = cxx_build_vtable_initializers(descriptor, destination_object);
    append_expression_sequence((SdsExpression **)&copy_sequence, (SdsExpression *)vtable_initializers);
  }
  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class != SDS_SYMBOL_MEMBER || !lib_strcmp(member->name, str_vbst) )
      break;
    if ( (member->flags & 0x2002000) == 0 && !header_is_function(&member->type_header) && member->name[0] != 58 )
    {
      copy_words8(&type, &member->type_header.kind_qualifiers);
      if ( ccm_qualifier_test(&type, 0x40u, 1u) )
      {
        if ( copy_operation_synthesis_state )
          copy_operation_synthesis_state = 2;
        else
          report_error_with_two_texts(
            str_can_t_generate_for_member,
            (int)&str_assignment_operator_2[(str_copy_constructor_2 - str_assignment_operator_2) & ((assignment_operation != 0) - 1)],
            (int)member->name);
      }
      else
      {
        member_copy = 0;
        if ( cxx_is_constructed_aggregate(&type) || cxx_is_array_of_constructed_type(&type) )
          member_copy = (SdsExpression *)cxx_build_subobject_copy(&destination_object->type_header, source_object, cursor, 0, 0, assignment_operation);
        if ( member_copy )
        {
append_member_copy:
          append_expression_sequence((SdsExpression **)&copy_sequence, (SdsExpression *)member_copy);
        }
        else
        {
          if ( derivation_has_kind8(&type) )
            cxx_reference_to_pointer_type(&type, &type);
          member_byte_offset = member->payload;
          stable_destination = (SdsExpression *)cxx_copy_stable_object_expression(destination_object);
          offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(stable_destination, member_byte_offset, &type);
          source_address = (int)cxx_member_address((SdsExpression *)&source_object->type_header);
          stable_source_address = (SdsExpression *)cxx_copy_stable_object_expression(source_address);
          source_member_address = (SdsExpression *)cxx_make_offset_argument_pair(stable_source_address, cursor->payload, &type);
          if ( !base_type_is_array(&cursor->type_header) )
          {
            source_member_value = make_indirection(source_member_address);
            destination_member = make_indirection(offset_argument_pair);
            member_assignment = make_assignment(EXPR_ASSIGN, destination_member, source_member_value);
            member_copy = (SdsExpression *)check_const_assignments((int)member_assignment);
            goto append_member_copy;
          }
          reference_member_copy = (SdsExpression *)cxx_build_reference_member_copy(&cursor->type_header, offset_argument_pair, source_member_address);
          append_expression_sequence((SdsExpression **)&copy_sequence, (SdsExpression *)reference_member_copy);
        }
      }
    }
  }
  if ( allocation_assignment )
  {
    if ( copy_sequence )
    {
      if ( stabilize_source )
        copy_sequence = make_comma_expression(EXPR_COMMA, stabilize_source, copy_sequence);
      if ( stabilize_destination )
        copy_sequence = make_comma_expression(EXPR_COMMA, stabilize_destination, copy_sequence);
      constructed_destination = (SdsExpression *)cxx_copy_stable_object_expression(destination_object);
      copy_sequence = make_comma_expression(EXPR_COMMA, copy_sequence, constructed_destination);
      allocation_failure_value = (SdsExpression *)cxx_copy_stable_object_expression(destination_object);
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
      copy_sequence = make_comma_expression(EXPR_COMMA, stabilize_source, copy_sequence);
    if ( stabilize_destination )
      return make_comma_expression(EXPR_COMMA, stabilize_destination, copy_sequence);
  }
  return copy_sequence;
}
