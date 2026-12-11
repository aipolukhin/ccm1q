/* 00426001 cxx_construct_object (READ: IDA. Parse direct or copy initialization of an object and attach its construction expression to the local block or static initialization queue. Whole-image callers discard EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *initializer_symbol __asm__("DAT_004bd630");
extern SdsNameListBlock *initializer_pending_count __asm__("DAT_004bd624");
extern SdsNameListBlock *cxx_static_constructor_list __asm__("DAT_004bc468");
extern unsigned int initializer_space_kind __asm__("DAT_004bd638");
extern unsigned int initializer_offset __asm__("DAT_004bd62c");
extern int initializer_not_file_scope __asm__("DAT_004bd628");
extern int initializer_has_code __asm__("DAT_004bd634");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern char str_cannot_use_initializer_with_a_004a4e94[] __asm__("s_cannot_use_()_initializer_with_a_004a4e94");
extern char str_constructor_conversion_ambiguity[] __asm__("s_constructor/conversion_ambiguity_004a4ebc");
extern int __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485d3e");
extern int __cdecl layout_initializer_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00449dc1");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl cxx_begin_full_expression(void) __asm__("FUN_0043bdeb");
extern SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");
extern int __cdecl make_address_of(_BYTE *expression) __asm__("FUN_0048b16c");
extern void __cdecl redirect_static_initializer_actions(int action_kind) __asm__("FUN_0040b0ba");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsCompilerActionCandidate *__cdecl add_data_pad(unsigned int space, unsigned int size) __asm__("FUN_0040a059");
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_address_of_function(int value) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char qualifier_mask, int derived_kind_mask) __asm__("FUN_0042fe77");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int next_token(void) __asm__("FUN_0041a750");
extern int unget_token(void) __asm__("FUN_0041a869");
extern SdsNodeCandidate *__cdecl parse_expression(int precedence) __asm__("FUN_00441093");
extern SdsNodeCandidate *__cdecl parse_nested(int precedence, int flags) __asm__("FUN_00440ca1");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern SdsNodeCandidate *__cdecl cxx_build_object_initialization(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *destination_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_0042666b");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **value_slot, int build_copy, _DWORD *ambiguous_out) __asm__("FUN_00427089");
extern int __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **node_slot) __asm__("FUN_00414e8b");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *format, int reported_text) __asm__("FUN_0048e270");
extern SdsNodeCandidate *__cdecl cxx_copy_construct(SdsNodeCandidate *destination_address, SdsNodeCandidate *source_expression) __asm__("FUN_00426e99");
extern SdsNodeCandidate *__cdecl cxx_build_constructor_call(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_00426824");
extern SdsNominalRecordCandidate *__cdecl cxx_find_copy_constructor(SdsNominalRecordCandidate *descriptor) __asm__("FUN_0041daf6");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern char __cdecl cxx_replay_member_access(SdsNominalRecordCandidate *pending_member, SdsNominalRecordCandidate *resolved_member) __asm__("FUN_0040195d");
extern SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **expression_slot, int preserve_value) __asm__("FUN_0043c070");
extern void __cdecl add_or_note_expression(int statement_tree) __asm__("FUN_0042bf31");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
void __cdecl cxx_construct_object(SdsTypeHeaderCandidate *object_type, int parenthesized) __asm__("FUN_00426001");

void __cdecl cxx_construct_object(SdsTypeHeaderCandidate *object_type, int parenthesized)
{
    if (type_base_code_is_768(object_type)) {
        if (parenthesized)
            ccm_raw_template_message(str_cannot_use_initializer_with_a_004a4e94);
        if (layout_initializer_type(object_type))
            copy_words8((unsigned int *)&initializer_symbol->type_header_18, (const unsigned int *)object_type);
        return;
    }

    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)ccm_function_descriptor(object_type);
    cxx_begin_full_expression();
    SdsNodeCandidate *object_address;
    if (initializer_symbol->record_class_14 == 96) {
        SdsNodeCandidate *object = make_variable_node((int)initializer_symbol);
        object_address = (SdsNodeCandidate *)make_address_of((_BYTE *)object);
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
    if (initializer_offset || type_base_code_is_768(&initializer_symbol->type_header_18))
        object_address = cxx_make_offset_argument_pair(object_address, initializer_offset, object_type);
    if (ccm_qualifier_test(&initializer_symbol->type_header_18, 0xc0, 3)) {
        SdsTypeHeaderCandidate writable_type;
        ccm_header_base_step(&object_address->type_header, &writable_type);
        clear_qualifiers(&writable_type, (char)0xc0, 3);
        make_pointer_type(&writable_type, &object_address->type_header);
    }

    SdsNodeCandidate *initialization;
    if (parenthesized) {
        SdsNodeCandidate *arguments = nullptr;
        if (next_token() != 14) {
            unget_token();
            arguments = decay_operand(parse_expression(2));
        }
        initialization = cxx_build_object_initialization(object_type, object_address, arguments, 0, 1);
    } else {
        SdsNodeCandidate *value = decay_operand(parse_nested(2, 0));
        if (is_struct_or_union_type(&value->type_header) &&
            struct_descriptor(&value->type_header) != (SdsTypeDescriptorCandidate *)owner) {
            SdsTypeHeaderCandidate value_type;
            copy_words8((unsigned int *)&value_type, (const unsigned int *)&value->type_header);
            int converts_by_constructor = convert_by_constructor(object_type, (_DWORD **)&value, 0, nullptr);
            if (cxx_convert_class_value(&value_type, object_type, converts_by_constructor ? nullptr : &value) &&
                converts_by_constructor)
                report_error_with_text(str_constructor_conversion_ambiguity, (int)cxx_class_name_text(owner));
        }
        if (is_struct_or_union_type(&value->type_header) &&
            struct_descriptor(&value->type_header) == (SdsTypeDescriptorCandidate *)owner) {
            initialization = cxx_copy_construct(object_address, value);
        } else {
            initialization = cxx_build_constructor_call(owner, object_address, value, 0, 1);
            SdsNominalRecordCandidate *copy_constructor = cxx_find_copy_constructor(owner);
            if (copy_constructor) {
                cxx_check_member_access(copy_constructor, 0, owner, nullptr, 0, nullptr, 0);
                cxx_replay_member_access(copy_constructor, copy_constructor);
            }
        }
    }

    if (!initialization)
        return;
    if (cxx_temporaries_pending)
        cxx_destroy_temporaries(&initialization, 0);
    if (initializer_symbol->record_class_14 == 96) {
        add_or_note_expression((int)initialization);
        initializer_symbol->flags_08 |= 2;
    } else if (initializer_not_file_scope) {
        initializer_has_code = 1;
        append_symbol_to_block_list((SdsNominalRecordCandidate *)initialization, &initializer_pending_count);
    } else {
        append_symbol_to_block_list((SdsNominalRecordCandidate *)initialization, &cxx_static_constructor_list);
    }
}
