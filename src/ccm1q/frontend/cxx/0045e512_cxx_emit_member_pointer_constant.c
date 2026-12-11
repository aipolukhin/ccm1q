/* 0045e512 cxx_emit_member_pointer_constant (READ: IDA. Emit the function address and displacement fields, including record padding, according to the owner class and the pointer representation.) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern char member_pointer_address_prefix[] __asm__("DAT_004a845c");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern char *__cdecl lib_strcat(char *destination, const char *source) __asm__("FUN_00496ef0");
extern _BYTE *__cdecl ccm_symbol_text(int symbol) __asm__("FUN_00454d09");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsCompilerActionCandidate *__cdecl add_data_pad(unsigned int space, unsigned int width) __asm__("FUN_0040a059");
extern SdsCompilerActionCandidate *__cdecl add_data_int(unsigned int space, unsigned int value, unsigned int width) __asm__("FUN_00409f57");
void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeaderCandidate *pointer_type, SdsNominalRecordCandidate *member, int member_offset, int virtual_offset) __asm__("FUN_0045e512");

void *__cdecl cxx_emit_member_pointer_constant(unsigned int space, SdsTypeHeaderCandidate *pointer_type, SdsNominalRecordCandidate *member, int member_offset, int virtual_offset)
{
    SdsTypeDescriptorCandidate *owner = struct_descriptor(pointer_type);
    SdsTypeHeaderCandidate member_type;
    ccm_header_base_step(pointer_type, &member_type);

    SdsNominalRecordCandidate *field;
    int position = 0;
    if (header_is_function(&member_type)) {
        field = *(SdsNominalRecordCandidate **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
        position = backend_type_size_bytes(&field->type_header_18);
        if (member) {
            char address[20];
            SdsTypeHeaderCandidate address_type;
            lib_strcpy(address, member_pointer_address_prefix);
            lib_strcat(address, (const char *)ccm_symbol_text((int)member));
            make_pointer_type(&member_type, &address_type);
            int type_class = backend_type_class(&address_type);
            add_data_address(space, position, type_class, address);
        } else {
            add_data_pad(space, position);
        }
        if (!(owner->pointer_storage_flags_0b & 6))
            return owner;
        field = field->next;
    } else {
        field = *(SdsNominalRecordCandidate **)ccm_function_descriptor(&cxx_member_data_pointer_virtual_base_type);
    }

    /* The representation's fields supply their byte offsets, including any padding. */
    int field_offset = *(_DWORD *)&field->flags_04;
    if (field_offset > position) {
        add_data_pad(space, field_offset - position);
        position = field_offset;
    }
    int field_width = backend_type_size_bytes(&field->type_header_18);
    add_data_int(space, member_offset, field_width);

    if (owner->pointer_storage_flags_0b & 4) {
        position += field_width;
        field = field->next;
        field_offset = *(_DWORD *)&field->flags_04;
        if (field_offset > position)
            add_data_pad(space, field_offset - position);
        field_width = backend_type_size_bytes(&field->type_header_18);
        return add_data_int(space, virtual_offset, field_width);
    }
    return owner;
}
