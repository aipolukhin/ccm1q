/* 00426409 cxx_default_construct_array_tail (READ: IDA. Default-construct the uninitialized tail of a class array, then emit or queue the expression according to storage duration. Whole-image caller discards EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *initializer_symbol __asm__("DAT_004bd630");
extern SdsNameListBlock *initializer_pending_count __asm__("DAT_004bd624");
extern SdsNameListBlock *cxx_static_constructor_list __asm__("DAT_004bc468");
extern unsigned int initializer_space_kind __asm__("DAT_004bd638");
extern unsigned int initializer_offset __asm__("DAT_004bd62c");
extern int initializer_not_file_scope __asm__("DAT_004bd628");
extern int initializer_has_code __asm__("DAT_004bd634");
extern int __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485d3e");
extern SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *original_type) __asm__("FUN_0042f862");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");
extern int __cdecl make_address_of(_BYTE *expression) __asm__("FUN_0048b16c");
extern void __cdecl redirect_static_initializer_actions(int action_kind) __asm__("FUN_0040b0ba");
extern SdsCompilerActionCandidate *__cdecl add_data_pad(unsigned int space, unsigned int size) __asm__("FUN_0040a059");
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_address_of_function(int value) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char qualifier_mask, int derived_kind_mask) __asm__("FUN_0042fe77");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNominalRecordCandidate *__cdecl first_constructor_record(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041d94f");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *table_slot, int slots) __asm__("FUN_004297e0");
extern int __cdecl set_derivation(int header, int entry, int kind, int payload) __asm__("FUN_004858ba");
extern int __cdecl set_derivation_at(int header, int entry, int kind, int payload) __asm__("FUN_0048587c");
extern int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeaderCandidate *array_type, int construction_mode) __asm__("FUN_0042783e");
extern void __cdecl add_or_note_expression(int statement_tree) __asm__("FUN_0042bf31");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
void __cdecl cxx_default_construct_array_tail(SdsTypeHeaderCandidate *element_type, unsigned int remaining_bytes) __asm__("FUN_00426409");

void __cdecl cxx_default_construct_array_tail(SdsTypeHeaderCandidate *element_type, unsigned int remaining_bytes)
{
    unsigned int offset = initializer_offset;
    SdsNominalRecordCandidate *owner;
    if (type_base_code_is_768(element_type)) {
        owner = (SdsNominalRecordCandidate *)cxx_underlying_class_descriptor((_DWORD *)element_type);
        offset += ccm_header_mode_word(element_type) - remaining_bytes;
    } else {
        owner = (SdsNominalRecordCandidate *)struct_descriptor(element_type);
    }

    SdsNodeCandidate *object_address;
    if (initializer_symbol->record_class_14 == 96) {
        SdsNodeCandidate *object = make_variable_node((int)initializer_symbol);
        object_address = (SdsNodeCandidate *)make_address_of((_BYTE *)object);
    } else {
        if (initializer_space_kind == 4)
            redirect_static_initializer_actions(17);
        if (initializer_space_kind != 3)
            add_data_pad(initializer_space_kind, remaining_bytes);
        int object = make_symbol_value((int)initializer_symbol, (int)element_type, 0);
        object_address = make_address_of_function(object);
    }
    SdsNodeCandidate *tail_address = cxx_make_offset_argument_pair(object_address, offset, element_type);
    SdsTypeHeaderCandidate array_type;
    if (ccm_qualifier_test(element_type, 0xc0, 3)) {
        ccm_header_base_step(&tail_address->type_header, &array_type);
        clear_qualifiers(&array_type, (char)0xc0, 3);
        make_pointer_type(&array_type, &tail_address->type_header);
    }

    SdsNominalRecordCandidate *constructor = first_constructor_record(owner);
    if (constructor)
        cxx_check_member_access(constructor, 0, owner, nullptr, 0, nullptr, 0);
    array_type.kind_qualifiers = element_type->kind_qualifiers;
    array_type.derivation_count = 1;
    array_type.derivation_index = 0;
    allocate_derivation_table((_DWORD *)&array_type.derivation_table, 2);
    set_derivation((int)&array_type, 0, 3, remaining_bytes);
    set_derivation_at((int)&array_type, 1, 0, (int)owner);
    int initialization = cxx_default_construct_array((int)tail_address, &array_type, 0);
    if (initializer_symbol->record_class_14 == 96) {
        add_or_note_expression(initialization);
        initializer_symbol->flags_08 |= 2;
    } else if (initializer_not_file_scope) {
        initializer_has_code = 1;
        append_symbol_to_block_list((SdsNominalRecordCandidate *)initialization, &initializer_pending_count);
    } else {
        append_symbol_to_block_list((SdsNominalRecordCandidate *)initialization, &cxx_static_constructor_list);
    }
}
