/* Parse and qualify the constructor initializer list, build base and member initialization expressions, and check remaining subobjects. Whole-image callers discard EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern unsigned int cxx_constructor_initializer_count;
extern SdsNameListBlock *cxx_constructor_initializer_list;
extern SdsClassLookupState cxx_class_depth;
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *cxx_function_record;
extern char identifier_text[];
extern char str_ctor_initializer_valid_only_for_c[];
extern char str_identifier_expected[];
extern char str_undefined_member_base[];
extern char str_member_base_initializer_is_a[];
extern char str_invalid_member_for_initiali[];
extern char str_invalid_base_class_for_init[];
extern char str_too_many_arguments_for_member_in[];
extern char str_temporary_needed_to_initialize_m[];
extern char str_ctinit[];
extern char str_virtual_base_initializer_for_abs[];
extern char str_ctinit_2[];
extern char str_not_followed_by_identifier[];
extern int next_token(void);
extern int unget_token(void);
extern char *copy_token_name(void);
extern int __cdecl expect_token(int token);
extern SdsExpression *__cdecl parse_expression(int precedence);
extern SdsExpression *__cdecl decay_operand(SdsExpression *operand);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl base_type_is_array(SdsTypeHeader *type_header);
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern int __cdecl ccm_find_internal_symbol(char lookup_flags);
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern SdsSymbol *__cdecl cxx_find_named_base_for_initializer(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous_out, int *access_out);
extern int __cdecl cxx_has_direct_base_record(SdsSymbol *target_base, SdsSymbol *base_scan);
extern char __cdecl report_error_with_text(char *format, int reported_text);
extern char __cdecl ccm_raw_template_message(char *message);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char __cdecl report_format_0x12(char *format, int reported_text);
extern int __cdecl cxx_argument_tree_count(const SdsExpression *arguments);
extern SdsSymbol *__cdecl cxx_this_symbol(void);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_variable_node(int symbol_entry);
extern SdsExpression *__cdecl make_indirection(SdsExpression *operand);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl cxx_reference_to_pointer_type(unsigned int *source_type, int destination_type);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char qualifier_mask, int derived_kind_mask);
extern SdsExpression *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_build_object_initialization(SdsTypeHeader *object_type, SdsExpression *destination_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl cxx_initialize_reference(SdsTypeHeader *reference_type, SdsExpression *initializer, int argument_index);
extern SdsExpression *__cdecl make_assignment(int operation, SdsExpression *left, SdsExpression *right);
extern int __cdecl check_const_assignments(int tree);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_virtual_base_member(SdsSymbol *descriptor, SdsSymbol *base_type);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_check_class_initialization(SdsSymbol *class_record, int completing_class);
void cxx_member_initializers(void);

static void find_initializer_target(int lookup_flags, int *token, SdsSymbol **member, SdsSymbol **base);
static SdsExpression *build_member_initializer(SdsSymbol *member, SdsExpression *object, SdsExpression *arguments, int argument_count);
static SdsExpression *build_base_initializer(SdsSymbol *base_path, SdsSymbol **base_entry, SdsTypeHeader *object_type, SdsExpression *object, SdsExpression *arguments);
static void record_initializer(SdsSymbol *entry, SdsExpression *expression);

void cxx_member_initializers(void)
{
    int token = next_token();
    if (!cxx_function_record || !(cxx_function_record->member_function_flags & 4)) {
        ccm_raw_template_message(str_ctor_initializer_valid_only_for_c);
        while (token != TOKEN_LEFT_BRACE && token != TOKEN_END_OF_FILE)
            token = next_token();
        unget_token();
        return;
    }

    cxx_constructor_initializer_list = 0;
    cxx_constructor_initializer_count = 0;
    for (SdsSymbol *base = next_base_class_record(cxx_current_class);
         base; base = next_base_class_record(base))
        base->constructor_initializer_slot = 0;

    SdsSymbol *member = cxx_current_class;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class != SDS_SYMBOL_MEMBER)
            break;
        if (!(member->flags & 0x2002000) && !header_is_function(&member->type_header))
            member->constructor_initializer_slot = 0;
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
            SdsSymbol *base = 0;
            find_initializer_target(lookup_flags, &token, &member, &base);
            expect_token(TOKEN_LEFT_PAREN);
            SdsExpression *arguments = 0;
            if (next_token() != TOKEN_RIGHT_PAREN) {
                unget_token();
                arguments = decay_operand(parse_expression(2));
                expect_token(TOKEN_RIGHT_PAREN);
            }

            int argument_count = cxx_argument_tree_count(arguments);
            SdsSymbol *this_symbol = cxx_this_symbol();
            SdsTypeHeader object_type;
            ccm_header_base_step(&this_symbol->type_header, &object_type);
            SdsExpression *object = make_indirection(make_variable_node((int)this_symbol));
            if (member)
                record_initializer(member, build_member_initializer(member, object, arguments, argument_count));
            if (base) {
                SdsSymbol *base_entry;
                SdsExpression *expression = build_base_initializer(base, &base_entry, &object_type, object, arguments);
                record_initializer(base_entry, expression);
            }
        } while (next_token() == TOKEN_COMMA);
    }

    unget_token();
    cxx_check_class_initialization(cxx_current_class, 0);
}

static void find_initializer_target(int lookup_flags, int *token, SdsSymbol **member, SdsSymbol **base)
{
    SdsClassLookupState lookup_state;
    if (lookup_flags)
        lookup_state.depth = 0;
    else
        cxx_copy_lookup_state(&lookup_state, &cxx_class_depth);

    SdsSymbol *base_class = 0;
    if (cxx_lookup_scope_name(&lookup_state, token, lookup_flags) || lookup_flags) {
        *member = 0;
        if (*token != TOKEN_IDENTIFIER) {
            ccm_raw_template_message(str_not_followed_by_identifier);
        } else if (lookup_state.depth) {
            SdsSymbol *scope = lookup_state.scopes[lookup_state.depth - 1];
            SdsTypeHeader *member_path;
            int access;
            if (cxx_find_member_in_class(scope, &base_class, &member_path, &access, 1) > 0)
                cxx_report_ambiguous_lookup((int)scope, (int)base_class, 0);
        } else {
            base_class = (SdsSymbol *)ccm_find_internal_symbol(1);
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
        *base = 0;
        *member = 0;
    } else if (*member) {
        SdsSymbol *entry = *member;
        if (entry->record_class != SDS_SYMBOL_MEMBER || (entry->flags & 0x2002400) ||
            header_is_function(&entry->type_header) || base_type_is_array(&entry->type_header)) {
            report_error_with_text(str_invalid_member_for_initiali, (int)identifier_text);
            *member = 0;
        }
    } else if (*base) {
        if (ambiguous || (!((*base)->flags & 0x2000000) &&
                          !cxx_has_direct_base_record(*base, cxx_current_class))) {
            report_error_with_text(str_invalid_base_class_for_init, (int)identifier_text);
            *base = 0;
        }
    } else {
        report_error_with_text(str_undefined_member_base, (int)identifier_text);
    }
}

static SdsExpression *build_member_initializer(SdsSymbol *member, SdsExpression *object, SdsExpression *arguments, int argument_count)
{
    SdsTypeHeader member_type;
    copy_words8((unsigned int *)&member_type, (const unsigned int *)&member->type_header);
    if (derivation_has_kind8(&member_type))
        cxx_reference_to_pointer_type((unsigned int *)&member_type, (int)&member_type);
    if (ccm_qualifier_test(&member_type, 0xc0, 3))
        clear_qualifiers(&member_type, (char)0xc0, 3);
    SdsExpression *address = cxx_make_offset_argument_pair(object, member->payload, &member_type);
    if (cxx_is_constructed_aggregate(&member_type))
        return cxx_build_object_initialization(&member_type, address, arguments, 0, 0);

    if (argument_count == 0) {
        arguments = make_int_constant(0);
    } else if (argument_count != 1) {
        ccm_raw_template_message(str_too_many_arguments_for_member_in);
        arguments = (SdsExpression *)arguments->high_word_or_right;
    }
    if (derivation_has_kind8(&member->type_header)) {
        arguments = cxx_initialize_reference(&member->type_header, arguments, 0);
        if (arguments && arguments->opcode == EXPR_COMMA)
            report_error_with_text(str_temporary_needed_to_initialize_m, (int)identifier_text);
    }

    SdsExpression *lvalue = make_indirection(address);
    return (SdsExpression *)check_const_assignments((int)make_assignment(EXPR_ASSIGN, lvalue, arguments));
}

static SdsExpression *build_base_initializer(SdsSymbol *base_path, SdsSymbol **base_entry, SdsTypeHeader *object_type, SdsExpression *object, SdsExpression *arguments)
{
    int fixed_offset;
    SdsSymbol *owner = (SdsSymbol *)complete_struct_descriptor(object_type);
    int byte_offset = cxx_base_offset(owner, base_path, &fixed_offset, 0);
    if (byte_offset == -1)
        ccm_template_error(str_ctinit);

    SdsSymbol *base_class = (SdsSymbol *)ccm_function_descriptor(&base_path->type_header);
    if (base_path->flags & 0x2000000) {
        *base_entry = cxx_find_virtual_base_member(cxx_current_class, base_class);
        if (cxx_current_class->flags & 0x8000)
            report_format_0x12(str_virtual_base_initializer_for_abs, (int)cxx_class_name_text(cxx_current_class));
    } else {
        *base_entry = base_path;
    }
    if (!*base_entry)
        ccm_template_error(str_ctinit_2);

    SdsTypeHeader base_type;
    copy_words8((unsigned int *)&base_type, (const unsigned int *)&base_path->type_header);
    SdsExpression *address = cxx_make_offset_argument_pair(object, byte_offset, &base_type);
    return cxx_build_object_initialization(&base_type, address, arguments, 1, 0);
}

static void record_initializer(SdsSymbol *entry, SdsExpression *expression)
{
    if (expression) {
        append_symbol_to_block_list((SdsSymbol *)expression, &cxx_constructor_initializer_list);
        entry->constructor_initializer_slot = ++cxx_constructor_initializer_count;
    }
}
