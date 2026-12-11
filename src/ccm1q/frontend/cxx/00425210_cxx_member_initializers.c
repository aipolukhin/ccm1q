/* 00425210 cxx_member_initializers (READ: IDA. Parse and qualify the constructor initializer list, build base and member initialization expressions, and check remaining subobjects. Whole-image callers discard EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern unsigned int cxx_constructor_initializer_count __asm__("DAT_004b74f0");
extern SdsNameListBlock *cxx_constructor_initializer_list __asm__("DAT_004b74f4");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate *cxx_function_record __asm__("DAT_004bdc18");
extern char identifier_text[] __asm__("DAT_004be4e0");
extern char str_ctor_initializer_valid_only_for_c[] __asm__("s_ctor-initializer_valid_only_for_c_004a4d1c");
extern char str_identifier_expected[] __asm__("s_identifier_expected_004a4d48");
extern char str_undefined_member_base[] __asm__("s_undefined_member/base_'%s'_004a4d5c");
extern char str_member_base_initializer_is_a[] __asm__("s_member/base_initializer_'%s'_is_a_004a4d78");
extern char str_invalid_member_for_initiali[] __asm__("s_invalid_member_'%s'_for_initiali_004a4da4");
extern char str_invalid_base_class_for_init[] __asm__("s_invalid_base_class_'%s'_for_init_004a4dc8");
extern char str_too_many_arguments_for_member_in[] __asm__("s_too_many_arguments_for_member_in_004a4df0");
extern char str_temporary_needed_to_initialize_m[] __asm__("s_temporary_needed_to_initialize_m_004a4e1c");
extern char str_ctinit[] __asm__("s_ctinit_004a4e48");
extern char str_virtual_base_initializer_for_abs[] __asm__("s_virtual_base_initializer_for_abs_004a4e50");
extern char str_ctinit_004a4e84[] __asm__("s_ctinit_004a4e84");
extern char str_not_followed_by_identifier[] __asm__("s_::_not_followed_by_identifier_004a5288");
extern int next_token(void) __asm__("FUN_0041a750");
extern int unget_token(void) __asm__("FUN_0041a869");
extern char *copy_token_name(void) __asm__("FUN_0041a8da");
extern int __cdecl expect_token(int token) __asm__("FUN_0045519a");
extern SdsNodeCandidate *__cdecl parse_expression(int precedence) __asm__("FUN_00441093");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *operand) __asm__("FUN_004899a0");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485d3e");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags) __asm__("FUN_0042a0e1");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern int __cdecl ccm_find_internal_symbol(char lookup_flags) __asm__("FUN_0047b644");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern SdsNominalRecordCandidate *__cdecl cxx_find_named_base_for_initializer(SdsNominalRecordCandidate *class_record) __asm__("FUN_004290ea");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous_out, int *access_out) __asm__("FUN_0042f8bb");
extern int __cdecl cxx_has_direct_base_record(SdsNominalRecordCandidate *target_base, SdsNominalRecordCandidate *base_scan) __asm__("FUN_0042fb44");
extern char __cdecl report_error_with_text(char *format, int reported_text) __asm__("FUN_0048e270");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char __cdecl report_format_0x12(char *format, int reported_text) __asm__("FUN_0048f7f0");
extern int __cdecl cxx_argument_tree_count(const SdsNodeCandidate *arguments) __asm__("FUN_004149d0");
extern SdsNominalRecordCandidate *__cdecl cxx_this_symbol(void) __asm__("FUN_00431546");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *operand) __asm__("FUN_0048b806");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl cxx_reference_to_pointer_type(_DWORD *source_type, int destination_type) __asm__("FUN_0042fe27");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char qualifier_mask, int derived_kind_mask) __asm__("FUN_0042fe77");
extern SdsNodeCandidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f697");
extern SdsNodeCandidate *__cdecl cxx_build_object_initialization(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *destination_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_0042666b");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_initialize_reference(SdsTypeHeaderCandidate *reference_type, SdsNodeCandidate *initializer, int argument_index) __asm__("FUN_0042cd2e");
extern SdsNodeCandidate *__cdecl make_assignment(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040f033");
extern int __cdecl check_const_assignments(int tree) __asm__("FUN_00406bf0");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern int __cdecl cxx_base_offset(SdsNominalRecordCandidate *derived_class, SdsNominalRecordCandidate *base_record, int *fixed_offset, int *virtual_pointer_offset) __asm__("FUN_0041e748");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_find_virtual_base_member(SdsNominalRecordCandidate *descriptor, SdsNominalRecordCandidate *base_type) __asm__("FUN_0041d7c0");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern SdsNominalRecordCandidate *__cdecl cxx_check_class_initialization(SdsNominalRecordCandidate *class_record, int completing_class) __asm__("FUN_0042737c");
void cxx_member_initializers(void) __asm__("FUN_00425210");

enum {
    TOKEN_OPEN_PAREN = 13,
    TOKEN_CLOSE_PAREN = 14,
    TOKEN_SEMICOLON = 39,
    TOKEN_COLON = 43,
    TOKEN_COMMA = 44,
    TOKEN_SCOPE = 53,
    TOKEN_IDENTIFIER = 57,
    TOKEN_OPEN_BRACE = 63
};

static void find_initializer_target(int lookup_flags, int *token, SdsNominalRecordCandidate **member, SdsNominalRecordCandidate **base);
static SdsNodeCandidate *build_member_initializer(SdsNominalRecordCandidate *member, SdsNodeCandidate *object, SdsNodeCandidate *arguments, int argument_count);
static SdsNodeCandidate *build_base_initializer(SdsNominalRecordCandidate *base_path, SdsNominalRecordCandidate **base_entry, SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object, SdsNodeCandidate *arguments);
static void record_initializer(SdsNominalRecordCandidate *entry, SdsNodeCandidate *expression);

void cxx_member_initializers(void)
{
    int token = next_token();
    if (!cxx_function_record || !(cxx_function_record->flags_06 & 4)) {
        ccm_raw_template_message(str_ctor_initializer_valid_only_for_c);
        while (token != TOKEN_SEMICOLON && token != TOKEN_OPEN_BRACE)
            token = next_token();
        unget_token();
        return;
    }

    cxx_constructor_initializer_list = nullptr;
    cxx_constructor_initializer_count = 0;
    for (SdsNominalRecordCandidate *base = next_base_class_record(cxx_current_class);
         base; base = next_base_class_record(base))
        base->constructor_initializer_slot_12 = 0;

    SdsNominalRecordCandidate *member = cxx_current_class;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class_14 != 'b')
            break;
        if (!(member->flags_08 & 0x2002000) && !header_is_function(&member->type_header_18))
            member->constructor_initializer_slot_12 = 0;
    }

    if (token == TOKEN_COLON) {
        do {
            int lookup_flags = 0;
            if (next_token() == TOKEN_SCOPE)
                lookup_flags = 16;
            else
                unget_token();
            if (next_token() != TOKEN_IDENTIFIER) {
                ccm_raw_template_message(str_identifier_expected);
                continue;
            }

            copy_token_name();
            SdsNominalRecordCandidate *base = nullptr;
            find_initializer_target(lookup_flags, &token, &member, &base);
            expect_token(TOKEN_OPEN_PAREN);
            SdsNodeCandidate *arguments = nullptr;
            if (next_token() != TOKEN_CLOSE_PAREN) {
                unget_token();
                arguments = decay_operand(parse_expression(2));
                expect_token(TOKEN_CLOSE_PAREN);
            }

            int argument_count = cxx_argument_tree_count(arguments);
            SdsNominalRecordCandidate *this_symbol = cxx_this_symbol();
            SdsTypeHeaderCandidate object_type;
            ccm_header_base_step(&this_symbol->type_header_18, &object_type);
            SdsNodeCandidate *object = make_indirection(make_variable_node((int)this_symbol));
            if (member)
                record_initializer(member, build_member_initializer(member, object, arguments, argument_count));
            if (base) {
                SdsNominalRecordCandidate *base_entry;
                SdsNodeCandidate *expression = build_base_initializer(base, &base_entry, &object_type, object, arguments);
                record_initializer(base_entry, expression);
            }
        } while (next_token() == TOKEN_COMMA);
    }

    unget_token();
    cxx_check_class_initialization(cxx_current_class, 0);
}

static void find_initializer_target(int lookup_flags, int *token, SdsNominalRecordCandidate **member, SdsNominalRecordCandidate **base)
{
    SdsClassLookupState lookup_state;
    if (lookup_flags)
        lookup_state.depth = 0;
    else
        cxx_copy_lookup_state(&lookup_state, &cxx_class_depth);

    SdsNominalRecordCandidate *base_class = nullptr;
    if (cxx_lookup_scope_name(&lookup_state, token, lookup_flags) || lookup_flags) {
        *member = nullptr;
        if (*token != TOKEN_IDENTIFIER) {
            ccm_raw_template_message(str_not_followed_by_identifier);
        } else if (lookup_state.depth) {
            SdsNominalRecordCandidate *scope = lookup_state.scopes[lookup_state.depth - 1];
            SdsTypeHeaderCandidate *member_path;
            int access;
            if (cxx_find_member_in_class(scope, &base_class, &member_path, &access, 1) > 0)
                cxx_report_ambiguous_lookup((int)scope, (int)base_class, 0);
        } else {
            base_class = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(1);
        }
    } else {
        *member = cxx_find_nested_tag(cxx_current_class, 0);
        base_class = cxx_find_named_base_for_initializer(cxx_current_class);
    }

    int ambiguous, access;
    if (base_class)
        *base = cxx_resolve_accessible_base_path((int)base_class, cxx_current_class, &ambiguous, &access);
    if (*base && *member) {
        report_error_with_text(str_member_base_initializer_is_a, (int)identifier_text);
        *base = nullptr;
        *member = nullptr;
    } else if (*member) {
        SdsNominalRecordCandidate *entry = *member;
        if (entry->record_class_14 != 'b' || (entry->flags_08 & 0x2002400) ||
            header_is_function(&entry->type_header_18) || type_base_code_is_768(&entry->type_header_18)) {
            report_error_with_text(str_invalid_member_for_initiali, (int)identifier_text);
            *member = nullptr;
        }
    } else if (*base) {
        if (ambiguous || (!((*base)->flags_08 & 0x2000000) &&
                          !cxx_has_direct_base_record(*base, cxx_current_class))) {
            report_error_with_text(str_invalid_base_class_for_init, (int)identifier_text);
            *base = nullptr;
        }
    } else {
        report_error_with_text(str_undefined_member_base, (int)identifier_text);
    }
}

static SdsNodeCandidate *build_member_initializer(SdsNominalRecordCandidate *member, SdsNodeCandidate *object, SdsNodeCandidate *arguments, int argument_count)
{
    SdsTypeHeaderCandidate member_type;
    copy_words8((unsigned int *)&member_type, (const unsigned int *)&member->type_header_18);
    if (derivation_has_kind8(&member_type))
        cxx_reference_to_pointer_type((_DWORD *)&member_type, (int)&member_type);
    if (ccm_qualifier_test(&member_type, 0xc0, 3))
        clear_qualifiers(&member_type, (char)0xc0, 3);
    SdsNodeCandidate *address = cxx_make_offset_argument_pair(object, *(_DWORD *)&member->flags_04, &member_type);
    if (cxx_is_constructed_aggregate(&member_type))
        return cxx_build_object_initialization(&member_type, address, arguments, 0, 0);

    if (argument_count == 0) {
        arguments = make_int_constant(0);
    } else if (argument_count != 1) {
        ccm_raw_template_message(str_too_many_arguments_for_member_in);
        arguments = (SdsNodeCandidate *)arguments->value_hi_or_right_20;
    }
    if (derivation_has_kind8(&member->type_header_18)) {
        arguments = cxx_initialize_reference(&member->type_header_18, arguments, 0);
        if (arguments && arguments->opcode == 49)
            report_error_with_text(str_temporary_needed_to_initialize_m, (int)identifier_text);
    }

    SdsNodeCandidate *lvalue = make_indirection(address);
    return (SdsNodeCandidate *)check_const_assignments((int)make_assignment(51, lvalue, arguments));
}

static SdsNodeCandidate *build_base_initializer(SdsNominalRecordCandidate *base_path, SdsNominalRecordCandidate **base_entry, SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object, SdsNodeCandidate *arguments)
{
    int fixed_offset;
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)complete_struct_descriptor(object_type);
    int byte_offset = cxx_base_offset(owner, base_path, &fixed_offset, nullptr);
    if (byte_offset == -1)
        ccm_template_error(str_ctinit);

    SdsNominalRecordCandidate *base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_path->type_header_18);
    if (base_path->flags_08 & 0x2000000) {
        *base_entry = cxx_find_virtual_base_member(cxx_current_class, base_class);
        if (cxx_current_class->flags_08 & 0x8000)
            report_format_0x12(str_virtual_base_initializer_for_abs, (int)cxx_class_name_text(cxx_current_class));
    } else {
        *base_entry = base_path;
    }
    if (!*base_entry)
        ccm_template_error(str_ctinit_004a4e84);

    SdsTypeHeaderCandidate base_type;
    copy_words8((unsigned int *)&base_type, (const unsigned int *)&base_path->type_header_18);
    SdsNodeCandidate *address = cxx_make_offset_argument_pair(object, byte_offset, &base_type);
    return cxx_build_object_initialization(&base_type, address, arguments, 1, 0);
}

static void record_initializer(SdsNominalRecordCandidate *entry, SdsNodeCandidate *expression)
{
    if (expression) {
        append_symbol_to_block_list((SdsNominalRecordCandidate *)expression, &cxx_constructor_initializer_list);
        entry->constructor_initializer_slot_12 = ++cxx_constructor_initializer_count;
    }
}
