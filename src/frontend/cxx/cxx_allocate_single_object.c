/* Builds the allocation call for a single class object unless the placement-argument lookup claims it. */
#include "compiler_abi.h"
extern unsigned int __cdecl cxx_probe_class_operator_new(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader *sizeof_result_type;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern unsigned int __cdecl cxx_call_operator_new(SdsExpression *argument_tree, SdsSymbol *class_record);
int __cdecl cxx_allocate_single_object(SdsTypeHeader *type_header);

int __cdecl cxx_allocate_single_object(SdsTypeHeader *type_header)
{
  unsigned int object_bytes;
  SdsExpression *size_argument;
  SdsTypeHeader *size_type;
  SdsTypeDescriptor *class_descriptor;

  if ( (int)cxx_probe_class_operator_new(type_header) > 0 )
    return 0;
  class_descriptor = struct_descriptor(type_header);
  size_type = sizeof_result_type;
  object_bytes = backend_type_size_bytes(type_header);
  size_argument = make_typed_constant(object_bytes, size_type);
  return cxx_call_operator_new(size_argument, (SdsSymbol *)class_descriptor);
}
