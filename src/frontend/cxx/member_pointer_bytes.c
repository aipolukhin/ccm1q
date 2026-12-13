/* Selects the member-pointer representation type from the storage flag and returns its size. */
#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_offset_type;
int __cdecl member_pointer_bytes(SdsTypeDescriptor *descriptor);

int __cdecl member_pointer_bytes(SdsTypeDescriptor *descriptor)
{
  SdsTypeDescriptor *representation_type;

  if ( (descriptor->pointer_storage_flags & 4) != 0 )
    representation_type = struct_descriptor(&cxx_member_data_pointer_virtual_base_type);
  else
    representation_type = struct_descriptor(&cxx_member_data_pointer_offset_type);
  return representation_type->size;
}
