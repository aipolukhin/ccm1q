/* Default-construct the uninitialized tail of a class array, then emit or queue the expression according to storage duration. Whole-image caller discards EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsSymbol *initializer_symbol;
extern SdsNameListBlock *initializer_pending_count;
extern SdsNameListBlock *cxx_static_constructor_list;
extern unsigned int initializer_space_kind;
extern unsigned int initializer_offset;
extern int initializer_not_file_scope;
extern int initializer_has_code;
extern int __cdecl base_type_is_array(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl cxx_underlying_class_descriptor(unsigned int *original_type);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_variable_node(int symbol_entry);
extern int __cdecl make_address_of(unsigned char *expression);
extern void __cdecl redirect_static_initializer_actions(int action_kind);
extern SdsAction *__cdecl add_data_pad(unsigned int space, unsigned int size);
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset);
extern SdsExpression *__cdecl make_address_of_function(int value);
extern SdsExpression *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char qualifier_mask, int derived_kind_mask);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *table_slot, int slots);
extern int __cdecl set_derivation(int header, int entry, int kind, int payload);
extern int __cdecl set_derivation_at(int header, int entry, int kind, int payload);
extern int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeader *array_type, int construction_mode);
extern void __cdecl add_or_note_expression(int statement_tree);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
void __cdecl cxx_default_construct_array_tail(SdsTypeHeader *element_type, unsigned int remaining_bytes);

void __cdecl cxx_default_construct_array_tail(SdsTypeHeader *element_type, unsigned int remaining_bytes)
{
    unsigned int offset = initializer_offset;
    SdsSymbol *owner;
    if (base_type_is_array(element_type)) {
        owner = (SdsSymbol *)cxx_underlying_class_descriptor((unsigned int *)element_type);
        offset += ccm_header_mode_word(element_type) - remaining_bytes;
    } else {
        owner = (SdsSymbol *)struct_descriptor(element_type);
    }

    SdsExpression *object_address;
    if (initializer_symbol->record_class == SDS_SYMBOL_FRAME_OBJECT) {
        SdsExpression *object = make_variable_node((int)initializer_symbol);
        object_address = (SdsExpression *)make_address_of((unsigned char *)object);
    } else {
        if (initializer_space_kind == 4)
            redirect_static_initializer_actions(17);
        if (initializer_space_kind != 3)
            add_data_pad(initializer_space_kind, remaining_bytes);
        int object = make_symbol_value((int)initializer_symbol, (int)element_type, 0);
        object_address = make_address_of_function(object);
    }
    SdsExpression *tail_address = cxx_make_offset_argument_pair(object_address, offset, element_type);
    SdsTypeHeader array_type;
    if (ccm_qualifier_test(element_type, 0xc0, 3)) {
        ccm_header_base_step(&tail_address->type_header, &array_type);
        clear_qualifiers(&array_type, (char)0xc0, 3);
        make_pointer_type(&array_type, &tail_address->type_header);
    }

    SdsSymbol *constructor = first_constructor_record(owner);
    if (constructor)
        cxx_check_member_access(constructor, 0, owner, 0, 0, 0, 0);
    array_type.kind_qualifiers = element_type->kind_qualifiers;
    array_type.derivation_count = 1;
    array_type.derivation_index = 0;
    allocate_derivation_table((unsigned int *)&array_type.derivation_table, 2);
    set_derivation((int)&array_type, 0, 3, remaining_bytes);
    set_derivation_at((int)&array_type, 1, 0, (int)owner);
    int initialization = cxx_default_construct_array((int)tail_address, &array_type, 0);
    if (initializer_symbol->record_class == SDS_SYMBOL_FRAME_OBJECT) {
        add_or_note_expression(initialization);
        initializer_symbol->flags |= 2;
    } else if (initializer_not_file_scope) {
        initializer_has_code = 1;
        append_symbol_to_block_list((SdsSymbol *)initialization, &initializer_pending_count);
    } else {
        append_symbol_to_block_list((SdsSymbol *)initialization, &cxx_static_constructor_list);
    }
}
