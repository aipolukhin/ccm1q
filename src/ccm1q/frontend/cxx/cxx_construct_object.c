/* Parse direct or copy initialization of an object and attach its construction expression to the local block or static initialization queue. Whole-image callers discard EAX. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsSymbol *initializer_symbol;
extern SdsNameListBlock *initializer_pending_count;
extern SdsNameListBlock *cxx_static_constructor_list;
extern unsigned int initializer_space_kind;
extern unsigned int initializer_offset;
extern int initializer_not_file_scope;
extern int initializer_has_code;
extern int cxx_temporaries_pending;
extern char str_cannot_use_initializer_with_a_2[];
extern char str_constructor_conversion_ambiguity[];
extern int __cdecl base_type_is_array(SdsTypeHeader *type_header);
extern int __cdecl layout_initializer_type(SdsTypeHeader *type_header);
extern char __cdecl ccm_raw_template_message(char *message);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_begin_full_expression(void);
extern SdsExpression *__cdecl make_variable_node(int symbol_entry);
extern int __cdecl make_address_of(unsigned char *expression);
extern void __cdecl redirect_static_initializer_actions(int action_kind);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsAction *__cdecl add_data_pad(unsigned int space, unsigned int size);
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset);
extern SdsExpression *__cdecl make_address_of_function(int value);
extern SdsExpression *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char qualifier_mask, int derived_kind_mask);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int next_token(void);
extern int unget_token(void);
extern SdsExpression *__cdecl parse_expression(int precedence);
extern SdsExpression *__cdecl parse_nested(int precedence, int flags);
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern SdsExpression *__cdecl cxx_build_object_initialization(SdsTypeHeader *object_type, SdsExpression *destination_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **value_slot, int build_copy, unsigned int *ambiguous_out);
extern int __cdecl cxx_convert_class_value(SdsTypeHeader *type_header, SdsTypeHeader *target_type, SdsExpression **node_slot);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_text(char *format, int reported_text);
extern SdsExpression *__cdecl cxx_copy_construct(SdsExpression *destination_address, SdsExpression *source_expression);
extern SdsExpression *__cdecl cxx_build_constructor_call(SdsSymbol *class_record, SdsExpression *object_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);
extern SdsSymbol *__cdecl cxx_find_copy_constructor(SdsSymbol *descriptor);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern char __cdecl cxx_replay_member_access(SdsSymbol *pending_member, SdsSymbol *resolved_member);
extern SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **expression_slot, int preserve_value);
extern void __cdecl add_or_note_expression(int statement_tree);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
void __cdecl cxx_construct_object(SdsTypeHeader *object_type, int parenthesized);

void __cdecl cxx_construct_object(SdsTypeHeader *object_type, int parenthesized)
{
    if (base_type_is_array(object_type)) {
        if (parenthesized)
            ccm_raw_template_message(str_cannot_use_initializer_with_a_2);
        if (layout_initializer_type(object_type))
            copy_words8((unsigned int *)&initializer_symbol->type_header, (const unsigned int *)object_type);
        return;
    }

    SdsSymbol *owner = (SdsSymbol *)ccm_function_descriptor(object_type);
    cxx_begin_full_expression();
    SdsExpression *object_address;
    if (initializer_symbol->record_class == SDS_SYMBOL_FRAME_OBJECT) {
        SdsExpression *object = make_variable_node((int)initializer_symbol);
        object_address = (SdsExpression *)make_address_of((unsigned char *)object);
    } else {
        if (initializer_space_kind == 4)
            redirect_static_initializer_actions(17);
        if (initializer_space_kind != 3) {
            int size = backend_type_size_bytes(object_type);
            add_data_pad(initializer_space_kind, size);
        }
        int value = make_symbol_value((int)initializer_symbol, (int)object_type, 0);
        object_address = make_address_of_function(value);
    }
    if (initializer_offset || base_type_is_array(&initializer_symbol->type_header))
        object_address = cxx_make_offset_argument_pair(object_address, initializer_offset, object_type);
    if (ccm_qualifier_test(&initializer_symbol->type_header, 0xc0, 3)) {
        SdsTypeHeader writable_type;
        ccm_header_base_step(&object_address->type_header, &writable_type);
        clear_qualifiers(&writable_type, (char)0xc0, 3);
        make_pointer_type(&writable_type, &object_address->type_header);
    }

    SdsExpression *initialization;
    if (parenthesized) {
        SdsExpression *arguments = 0;
        if (next_token() != TOKEN_RIGHT_PAREN) {
            unget_token();
            arguments = decay_operand(parse_expression(2));
        }
        initialization = cxx_build_object_initialization(object_type, object_address, arguments, 0, 1);
    } else {
        SdsExpression *value = decay_operand(parse_nested(2, 0));
        if (is_struct_or_union_type(&value->type_header) &&
            struct_descriptor(&value->type_header) != (SdsTypeDescriptor *)owner) {
            SdsTypeHeader value_type;
            copy_words8((unsigned int *)&value_type, (const unsigned int *)&value->type_header);
            int converts_by_constructor = convert_by_constructor(object_type, (unsigned int **)&value, 0, 0);
            if (cxx_convert_class_value(&value_type, object_type, converts_by_constructor ? 0 : &value) &&
                converts_by_constructor)
                report_error_with_text(str_constructor_conversion_ambiguity, (int)cxx_class_name_text(owner));
        }
        if (is_struct_or_union_type(&value->type_header) &&
            struct_descriptor(&value->type_header) == (SdsTypeDescriptor *)owner) {
            initialization = cxx_copy_construct(object_address, value);
        } else {
            initialization = cxx_build_constructor_call(owner, object_address, value, 0, 1);
            SdsSymbol *copy_constructor = cxx_find_copy_constructor(owner);
            if (copy_constructor) {
                cxx_check_member_access(copy_constructor, 0, owner, 0, 0, 0, 0);
                cxx_replay_member_access(copy_constructor, copy_constructor);
            }
        }
    }

    if (!initialization)
        return;
    if (cxx_temporaries_pending)
        cxx_destroy_temporaries(&initialization, 0);
    if (initializer_symbol->record_class == SDS_SYMBOL_FRAME_OBJECT) {
        add_or_note_expression((int)initialization);
        initializer_symbol->flags |= 2;
    } else if (initializer_not_file_scope) {
        initializer_has_code = 1;
        append_symbol_to_block_list((SdsSymbol *)initialization, &initializer_pending_count);
    } else {
        append_symbol_to_block_list((SdsSymbol *)initialization, &cxx_static_constructor_list);
    }
}
