/* Tests whether assignment or construction of a class type accepts a const source. */
#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_copy_assignment(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl cxx_find_copy_constructor(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl cxx_find_const_copy_overload(SdsSymbol *member, SdsSymbol *descriptor, int);
int __cdecl cxx_type_can_copy_const(SdsTypeHeader *type_header, int assignment_operation);

int __cdecl cxx_type_can_copy_const(SdsTypeHeader *type_header, int assignment_operation)
{
  SdsSymbol *copy_method;
  SdsSymbol *descriptor;

  descriptor = (SdsSymbol *)struct_descriptor(type_header);
  if ( assignment_operation )
    copy_method = cxx_find_copy_assignment(descriptor);
  else
    copy_method = cxx_find_copy_constructor(descriptor);
  return !copy_method || cxx_find_const_copy_overload(copy_method, descriptor, assignment_operation);
}
