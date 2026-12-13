/* Finds or synthesizes the class destructor and constructs the vector destruction expression. */
#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl cxx_underlying_class_descriptor(unsigned int *);
extern int __cdecl make_tagged_type(int, int);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_find_virtual_cast_thunk(SdsSymbol *, int);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *descriptor, SdsExpression *, char, int, unsigned int *);
extern SdsSymbol *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeader *, int, SdsSymbol *);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsTypeHeader *sizeof_result_type;
extern unsigned int __cdecl cxx_build_vector_new_delete_call(int, SdsSymbol *class_record, SdsSymbol *symbol, SdsExpression *node, SdsExpression *, int);
int __cdecl cxx_build_vector_destructor(unsigned int *object_expression, SdsTypeHeader *type_header, int destructor_flags);

int __cdecl cxx_build_vector_destructor(unsigned int *object_expression, SdsTypeHeader *type_header, int destructor_flags)
{
  SdsExpression *object_probe_copy;
  SdsExpression *stable_probe_address;
  SdsExpression *stable_object;
  SdsExpression *array_extent_argument;
  unsigned int array_bytes;
  SdsSymbol *class_destructor;
  SdsExpression *converted_probe_address;
  SdsExpression *element_address;
  SdsTypeHeader target_type;
  SdsSymbol *class_record;

  class_record = (SdsSymbol *)cxx_underlying_class_descriptor(type_header);
  make_tagged_type((int)&target_type, (int)class_record);
  make_pointer_type(&target_type, &target_type);
  class_destructor = cxx_find_class_destructor(class_record);
  if ( !class_destructor )
  {
    class_destructor = cxx_find_virtual_cast_thunk(class_record, 2);
    if ( !class_destructor )
    {
      object_probe_copy = backend_copy_expression_node(object_expression);
      converted_probe_address = backend_convert_expression_type(object_probe_copy, &target_type);
      stable_probe_address = cxx_copy_stable_object_expression(converted_probe_address);
      if ( !cxx_synthesize_destructor(class_record, stable_probe_address, 2, 0, 0) )
        return 0;
      class_destructor = cxx_create_virtual_cast_thunk(&target_type, 2, 0);
    }
  }
  stable_object = cxx_copy_stable_object_expression(object_expression);
  element_address = backend_convert_expression_type(stable_object, &target_type);
  if ( destructor_flags )
    array_bytes = 0;
  else
    array_bytes = backend_type_size_bytes(type_header);
  array_extent_argument = make_typed_constant(array_bytes, sizeof_result_type);
  return cxx_build_vector_new_delete_call(1, class_record, class_destructor, element_address, array_extent_argument, destructor_flags);
}
