/* 0045bc99 member_pointer_bytes (READ: IDA. Selects the member-pointer representation type from the storage flag and returns its size.) */
#include "ccm1q_raw.h"
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_offset_type __asm__("DAT_004a8090");
int __cdecl member_pointer_bytes(SdsTypeDescriptorCandidate *descriptor) __asm__("FUN_0045bc99");

int __cdecl member_pointer_bytes(SdsTypeDescriptorCandidate *descriptor)
{
  SdsTypeDescriptorCandidate *representation_type;

  if ( (descriptor->pointer_storage_flags_0b & 4) != 0 )
    representation_type = struct_descriptor(&cxx_member_data_pointer_virtual_base_type);
  else
    representation_type = struct_descriptor(&cxx_member_data_pointer_offset_type);
  return representation_type->size_04;
}
