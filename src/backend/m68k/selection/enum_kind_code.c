#include "compiler_abi.h"
#include "options_file.h"
extern SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header);
extern int integer_class_of_size(int object_size);
int enum_kind_code(SdsTypeHeader *type_header)
{
  SdsTypeDescriptor *enum_descriptor;
  int underlying_kind;

  if ( compiler_options.dialect )
    enum_descriptor = struct_descriptor(type_header);
  else
    enum_descriptor = complete_struct_descriptor(type_header);
  underlying_kind = integer_class_of_size(enum_descriptor->size);
  if ( underlying_kind )
    return underlying_kind;
  else
    return 4;
}
