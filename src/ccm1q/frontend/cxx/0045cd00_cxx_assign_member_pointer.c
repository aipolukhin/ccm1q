/* 0045cd00 cxx_assign_member_pointer (READ: IDA. Stabilize operand addresses and assign the code pointer, member displacement, and virtual-base displacement where present.) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl cxx_decode_constant_member_pointer(SdsNodeCandidate **expression_slot, SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate **member, int *member_offset, int *virtual_offset) __asm__("FUN_0045c9a9");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");
extern SdsNodeCandidate *__cdecl cxx_stabilize_member_pointer_address(SdsNodeCandidate *address_expression, SdsNodeCandidate **sequence) __asm__("FUN_0045c910");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNodeCandidate *__cdecl make_symbol_node(SdsDerivationEntryCandidate *entry, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004554f0");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int value, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(SdsNodeCandidate *expression) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *expression) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040d010");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");
SdsNodeCandidate *__cdecl cxx_assign_member_pointer(SdsNodeCandidate *target, SdsNodeCandidate *value, SdsTypeHeaderCandidate *target_type) __asm__("FUN_0045cd00");

static SdsNodeCandidate *member_pointer_field(SdsNodeCandidate *address, unsigned int offset, SdsTypeHeaderCandidate *type_header);

SdsNodeCandidate *__cdecl cxx_assign_member_pointer(SdsNodeCandidate *target, SdsNodeCandidate *value, SdsTypeHeaderCandidate *target_type)
{
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(target_type);
    SdsTypeHeaderCandidate member_type;
    ccm_header_base_step(target_type, &member_type);
    SdsNodeCandidate *address_setup = nullptr;
    SdsNominalRecordCandidate *member;
    int member_offset, virtual_offset;
    int constant = cxx_decode_constant_member_pointer(&value, owner, &member, &member_offset, &virtual_offset);
    if (!constant) {
        value = cxx_member_address(value);
        cxx_stabilize_member_pointer_address(value, &address_setup);
    }
    target = cxx_member_address(target);
    cxx_stabilize_member_pointer_address(target, &address_setup);

    SdsNodeCandidate *sequence = nullptr;
    SdsNominalRecordCandidate **fields = (SdsNominalRecordCandidate **)ccm_function_descriptor(&cxx_member_data_pointer_virtual_base_type);
    if (header_is_function(&member_type)) {
        SdsTypeHeaderCandidate code_pointer_type;
        make_pointer_type(&member_type, &code_pointer_type);
        SdsNodeCandidate *source_value;
        if (constant) {
            if (member)
                source_value = make_symbol_node((SdsDerivationEntryCandidate *)member, &member_type);
            else
                source_value = make_typed_constant(0, &code_pointer_type);
        } else {
            source_value = member_pointer_field(value, 0, &code_pointer_type);
        }
        SdsNodeCandidate *destination = member_pointer_field(target, 0, &code_pointer_type);
        sequence = make_assignment(51, destination, source_value);
        if (address_setup) {
            sequence = ccm1q_construct_49_50(49, address_setup, sequence);
            address_setup = nullptr;
        }
        if (!(owner->flags_08 & 0x6000000))
            return sequence;

        SdsNominalRecordCandidate *first_field = *(SdsNominalRecordCandidate **)ccm_function_descriptor(&cxx_member_function_pointer_virtual_base_type);
        fields = &first_field->next;
    }

    /* The displacement fields follow the code pointer in the method representation. */
    SdsNominalRecordCandidate *field = *fields;
    unsigned int field_offset = *(_DWORD *)&field->flags_04;
    SdsNodeCandidate *source_value;
    if (constant)
        source_value = make_typed_constant(member_offset, sizeof_result_type);
    else
        source_value = member_pointer_field(value, field_offset, sizeof_result_type);
    SdsNodeCandidate *destination = member_pointer_field(target, field_offset, sizeof_result_type);
    SdsNodeCandidate *assignment = make_assignment(51, destination, source_value);
    append_expression_sequence(&sequence, assignment);
    if (address_setup)
        sequence = ccm1q_construct_49_50(49, address_setup, sequence);

    if (!(owner->flags_08 & 0x4000000))
        return sequence;
    field = field->next;
    field_offset = *(_DWORD *)&field->flags_04;
    destination = member_pointer_field(target, field_offset, sizeof_result_type);
    if (constant)
        source_value = make_typed_constant(virtual_offset, sizeof_result_type);
    else
        source_value = member_pointer_field(value, field_offset, sizeof_result_type);
    assignment = make_assignment(51, destination, source_value);
    return ccm1q_construct_49_50(49, sequence, assignment);
}

static SdsNodeCandidate *member_pointer_field(SdsNodeCandidate *address, unsigned int offset, SdsTypeHeaderCandidate *type_header)
{
    SdsNodeCandidate *copy = cxx_copy_stable_object_expression(address);
    return make_indirection(cxx_make_offset_argument_pair(copy, offset, type_header));
}
