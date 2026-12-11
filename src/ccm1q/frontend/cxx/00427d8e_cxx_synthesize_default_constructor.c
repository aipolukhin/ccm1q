/* 00427d8e cxx_synthesize_default_constructor (READ: IDA. Builds base and member initialization, virtual base pointers and virtual table assignments for a default constructor.) */
#include "ccm1q_raw.h"
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern _DWORD __cdecl cxx_allocate_single_object(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00460684");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern _DWORD __cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_list(SdsNominalRecordCandidate *class_record) __asm__("FUN_0041d735");
extern SdsNominalRecordCandidate *__cdecl cxx_append_virtual_base_initializers(int a1, int a2, SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *a4, int a5) __asm__("FUN_0041e109");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl cxx_build_subobject_constructor(SdsTypeHeaderCandidate *source, SdsNominalRecordCandidate *a2, SdsNominalRecordCandidate *base_record, int a4) __asm__("FUN_0042771f");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **, SdsNodeCandidate *) __asm__("FUN_0042bee5");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_vbas[] __asm__("s_:vbas_004a3fa0");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNodeCandidate *__cdecl cxx_build_vtable_initializers(SdsNominalRecordCandidate *, SdsNodeCandidate *) __asm__("FUN_0048cfb8");
extern char str_vbst[] __asm__("s_:vbst_004a3f98");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_ivbp[] __asm__("s_:ivbp_004a3f90");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type) __asm__("FUN_0042f697");
extern _DWORD __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");
extern SdsNodeCandidate *__cdecl make_conditional(SdsNodeCandidate *, SdsNodeCandidate *node, SdsNodeCandidate *) __asm__("FUN_004101bc");
SdsNodeCandidate *__cdecl cxx_synthesize_default_constructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, int constructor_mode) __asm__("FUN_00427d8e");

SdsNodeCandidate *__cdecl cxx_synthesize_default_constructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, int constructor_mode)
{
  SdsNodeCandidate *allocation_destination;
  SdsNodeCandidate *stabilization_destination;
  SdsNodeCandidate *constructed_object;
  SdsNodeCandidate *converted_initializers;
  SdsNodeCandidate *allocated_address;
  SdsNodeCandidate *allocation_failure_value;
  SdsNodeCandidate *initializers;
  SdsNodeCandidate *node;
  SdsTypeHeaderCandidate source;
  SdsTypeHeaderCandidate target_type;
  SdsNodeCandidate *allocation_assignment;
  SdsNominalRecordCandidate *member;
  SdsNominalRecordCandidate *cursor;
  SdsNodeCandidate *stabilize_object;

  allocation_assignment = nullptr;
  stabilize_object = nullptr;
  if ( !object_expression )
  {
    make_tagged_type((int)&source, (int)descriptor);
    node = (SdsNodeCandidate *)cxx_allocate_single_object(&source);
    if ( node )
    {
      make_pointer_type(&source, &target_type);
      object_expression = make_temporary(&target_type);
      allocated_address = backend_convert_expression_type(node, &target_type);
      allocation_destination = (SdsNodeCandidate *)cxx_copy_stable_object_expression(object_expression);
      allocation_assignment = make_assignment(51, allocation_destination, allocated_address);
    }
  }
  if ( has_side_effects((int)object_expression) )
  {
    node = make_temporary(&object_expression->type_header);
    stabilization_destination = copy_expression_tree(node);
    stabilize_object = make_assignment(51, stabilization_destination, object_expression);
    object_expression = node;
    if ( allocation_assignment )
      allocation_assignment = ccm1q_construct_49_50(49, allocation_assignment, stabilize_object);
  }
  initializers = nullptr;
  if ( !constructor_mode )
  {
    cursor = cxx_find_virtual_base_list(descriptor);
    if ( cursor )
    {
      cxx_append_virtual_base_initializers((int)&initializers, (int)object_expression, descriptor, descriptor, 0);
      while ( 1 )
      {
        next_member_record(&cursor, &cursor);
        if ( !cursor || cursor->record_class_14 != 98 )
          break;
        if ( !lib_strcmp(cursor->name_prefix_30, str_vbas) )
        {
          node = (SdsNodeCandidate *)cxx_build_subobject_constructor(&object_expression->type_header, cursor, nullptr, 1);
          append_expression_sequence((SdsNodeCandidate **)&initializers, (SdsNodeCandidate *)node);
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
      node = (SdsNodeCandidate *)cxx_build_subobject_constructor(&object_expression->type_header, nullptr, cursor, 1);
      append_expression_sequence((SdsNodeCandidate **)&initializers, (SdsNodeCandidate *)node);
    }
  }
  node = cxx_build_vtable_initializers(descriptor, object_expression);
  append_expression_sequence((SdsNodeCandidate **)&initializers, (SdsNodeCandidate *)node);
  cursor = descriptor;
  while ( 1 )
  {
    next_member_record(&cursor, &cursor);
    if ( !cursor )
      break;
    member = cursor;
    if ( cursor->record_class_14 != 98 || !lib_strcmp(cursor->name_prefix_30, str_vbst) )
      break;
    if ( (member->flags_08 & 0x2002000) == 0
      && !header_is_function(&member->type_header_18)
      && lib_strcmp(cursor->name_prefix_30, str_ivbp)
      && (cxx_is_constructed_aggregate(&member->type_header_18) || cxx_is_array_of_constructed_type(&member->type_header_18)) )
    {
      node = (SdsNodeCandidate *)cxx_build_subobject_constructor(&object_expression->type_header, cursor, nullptr, 0);
      append_expression_sequence((SdsNodeCandidate **)&initializers, (SdsNodeCandidate *)node);
    }
  }
  if ( allocation_assignment )
  {
    if ( initializers )
    {
      constructed_object = (SdsNodeCandidate *)cxx_copy_stable_object_expression(object_expression);
      initializers = ccm1q_construct_49_50(49, initializers, constructed_object);
      allocation_failure_value = (SdsNodeCandidate *)cxx_copy_stable_object_expression(object_expression);
      converted_initializers = backend_convert_expression_type(initializers, &target_type);
      return make_conditional(allocation_assignment, converted_initializers, allocation_failure_value);
    }
    else
    {
      return allocation_assignment;
    }
  }
  else if ( initializers && stabilize_object )
  {
    return ccm1q_construct_49_50(49, stabilize_object, initializers);
  }
  return initializers;
}
