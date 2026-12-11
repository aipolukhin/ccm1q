/* 0045bce1 member_function_pointer_bytes (READ: IDA. Choose the address, this-adjusted, or virtual-base representation from flags 2 and 4 and return its descriptor size.) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate cxx_member_function_pointer_address_type __asm__("DAT_004a8078");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_adjusted_type __asm__("DAT_004a8080");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
int __cdecl member_function_pointer_bytes(const SdsTypeDescriptorCandidate *descriptor) __asm__("FUN_0045bce1");

int __cdecl member_function_pointer_bytes(const SdsTypeDescriptorCandidate *descriptor)
{
    SdsTypeHeaderCandidate *representation = &cxx_member_function_pointer_address_type;
    if (descriptor->pointer_storage_flags_0b & 4)
        representation = &cxx_member_function_pointer_virtual_base_type;
    else if (descriptor->pointer_storage_flags_0b & 2)
        representation = &cxx_member_function_pointer_adjusted_type;
    return struct_descriptor(representation)->size_04;
}
