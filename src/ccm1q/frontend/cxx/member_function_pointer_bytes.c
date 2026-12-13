/* Choose the address, this-adjusted, or virtual-base representation from flags 2 and 4 and return its descriptor size. */
#include "compiler_abi.h"
extern SdsTypeHeader cxx_member_function_pointer_address_type;
extern SdsTypeHeader cxx_member_function_pointer_adjusted_type;
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
int __cdecl member_function_pointer_bytes(const SdsTypeDescriptor *descriptor);

int __cdecl member_function_pointer_bytes(const SdsTypeDescriptor *descriptor)
{
    SdsTypeHeader *representation = &cxx_member_function_pointer_address_type;
    if (descriptor->pointer_storage_flags & 4)
        representation = &cxx_member_function_pointer_virtual_base_type;
    else if (descriptor->pointer_storage_flags & 2)
        representation = &cxx_member_function_pointer_adjusted_type;
    return struct_descriptor(representation)->size;
}
