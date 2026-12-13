/* Emit the function address and displacement fields, including record padding, according to the owner class and the pointer representation. */
#include "compiler_abi.h"
#include "ir_data_actions.h"
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern char member_pointer_address_prefix[];
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern char *__cdecl lib_strcat(char *destination, const char *source);
extern unsigned char *__cdecl ccm_symbol_text(int symbol);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsAction *__cdecl add_data_pad(unsigned int space, unsigned int width);
extern SdsAction *__cdecl add_data_int(unsigned int space, unsigned int value, unsigned int width);
void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeader *pointer_type, SdsSymbol *member, int member_offset, int virtual_offset);

void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeader *pointer_type, SdsSymbol *member, int member_offset, int virtual_offset)
{
    SdsTypeDescriptor *owner = struct_descriptor(pointer_type);
    SdsTypeHeader member_type;
    ccm_header_base_step(pointer_type, &member_type);

    SdsSymbol *field;
    int position = 0;
    if (header_is_function(&member_type)) {
        field = *(SdsSymbol **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
        position = backend_type_size_bytes(&field->type_header);
        if (member) {
            char address[20];
            SdsTypeHeader address_type;
            lib_strcpy(address, member_pointer_address_prefix);
            lib_strcat(address, (const char *)ccm_symbol_text((int)member));
            make_pointer_type(&member_type, &address_type);
            int type_class = backend_type_class(&address_type);
            add_data_address(space, position, type_class, address);
        } else {
            add_data_pad(space, position);
        }
        if (!(owner->pointer_storage_flags & 6))
            return owner;
        field = field->next;
    } else {
        field = *(SdsSymbol **)ccm_function_descriptor(&cxx_member_data_pointer_virtual_base_type);
    }

    /* The representation's fields supply their byte offsets, including any padding. */
    int field_offset = field->payload;
    if (field_offset > position) {
        add_data_pad(space, field_offset - position);
        position = field_offset;
    }
    int field_width = backend_type_size_bytes(&field->type_header);
    add_data_int(space, member_offset, field_width);

    if (owner->pointer_storage_flags & 4) {
        position += field_width;
        field = field->next;
        field_offset = field->payload;
        if (field_offset > position)
            add_data_pad(space, field_offset - position);
        field_width = backend_type_size_bytes(&field->type_header);
        return add_data_int(space, virtual_offset, field_width);
    }
    return owner;
}
