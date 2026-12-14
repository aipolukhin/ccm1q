/* Tests whether assignment or construction of a class type accepts a const source. */
#include "compiler_abi.h"
#include "cxx_record_types.h"

SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
SdsSymbol *cxx_find_copy_assignment(SdsSymbol *descriptor);
SdsSymbol *cxx_find_copy_constructor(SdsSymbol *descriptor);
SdsSymbol *cxx_find_const_copy_overload(SdsSymbol *member, SdsSymbol *descriptor, int);
int cxx_type_can_copy_const(SdsTypeHeader *type_header, int assignment_operation)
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
