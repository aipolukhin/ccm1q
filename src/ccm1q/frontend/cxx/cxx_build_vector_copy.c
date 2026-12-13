/* Selects or creates a class copy helper and builds the vector apply call. */
#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl cxx_underlying_class_descriptor(unsigned int *original_type);
extern int __cdecl make_tagged_type(int, int);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsSymbol *__cdecl cxx_find_copy_assignment(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl cxx_find_copy_constructor(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsSymbol *__cdecl cxx_find_virtual_cast_thunk(SdsSymbol *, int);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl cxx_synthesize_copy_operation(SdsSymbol *descriptor, SdsExpression *, SdsExpression *type_header, int, int);
extern SdsSymbol *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeader *, int, SdsSymbol *);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_build_vector_apply_call(SdsExpression *node, SdsExpression *counterpart, int element_size, int array_bytes, SdsSymbol *symbol, SdsSymbol *class_record);
SdsExpression *__cdecl cxx_build_vector_copy(SdsExpression *destination_object, SdsExpression *source_object, SdsTypeHeader *type_header, int assignment_operation);

SdsExpression *__cdecl cxx_build_vector_copy(SdsExpression *destination_object, SdsExpression *source_object, SdsTypeHeader *type_header, int assignment_operation)
{
  SdsExpression *destination_probe_copy;
  SdsExpression *source_probe_copy;
  SdsExpression *source_probe_address;
  SdsExpression *converted_probe_address;
  SdsExpression *stable_destination;
  SdsExpression *source_address;
  SdsExpression *stable_source_address;
  int array_bytes;
  SdsExpression *probe_source_lvalue;
  SdsExpression *converted_source;
  SdsSymbol *copy_helper;
  SdsExpression *converted_destination;
  SdsTypeHeader target_type;
  int thunk_kind;
  SdsSymbol *descriptor;
  SdsSymbol *declared_copy_method;
  int needs_thunk = 1;

  descriptor = (SdsSymbol *)cxx_underlying_class_descriptor((unsigned int *)type_header);
  make_tagged_type((int)&target_type, (int)descriptor);
  make_pointer_type(&target_type, &target_type);
  if ( assignment_operation )
    declared_copy_method = cxx_find_copy_assignment(descriptor);
  else
    declared_copy_method = cxx_find_copy_constructor(descriptor);
  if ( declared_copy_method && !assignment_operation )
  {
    int marked_count;
    copy_helper = cxx_find_virtual_base_list(descriptor);
    cxx_count_function_parameters(&marked_count, &declared_copy_method->type_header, 8u);
    needs_thunk = marked_count || copy_helper;
  }
   


  if ( needs_thunk )
  {
    thunk_kind = assignment_operation ? 4 : 3;
    copy_helper = cxx_find_virtual_cast_thunk(descriptor, thunk_kind);
    if ( !copy_helper )
    {
      if ( !declared_copy_method )
      {
        destination_probe_copy = backend_copy_expression_node(destination_object);
        converted_destination = backend_convert_expression_type(destination_probe_copy, &target_type);
        source_probe_copy = backend_copy_expression_node(source_object);
        source_probe_address = make_address_of_function((int)source_probe_copy);
        converted_probe_address = backend_convert_expression_type(source_probe_address, &target_type);
        probe_source_lvalue = make_indirection(converted_probe_address);
        if ( !cxx_synthesize_copy_operation(descriptor, converted_destination, probe_source_lvalue, 0, assignment_operation) )
          return 0;
      }
      copy_helper = cxx_create_virtual_cast_thunk(&target_type, thunk_kind, declared_copy_method);
    }
  }
  stable_destination = cxx_copy_stable_object_expression((unsigned int *)destination_object);
  converted_destination = backend_convert_expression_type(stable_destination, &target_type);
  source_address = make_address_of_function((int)source_object);
  stable_source_address = cxx_copy_stable_object_expression((unsigned int *)source_address);
  converted_source = backend_convert_expression_type(stable_source_address, &target_type);
  array_bytes = backend_type_size_bytes(type_header);
  return cxx_build_vector_apply_call(converted_destination, converted_source, descriptor->payload, array_bytes, copy_helper, descriptor);
}
