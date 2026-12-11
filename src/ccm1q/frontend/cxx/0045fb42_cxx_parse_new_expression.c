/* 0045fb42 cxx_parse_new_expression (READ: IDA. Parse an optional placement list, type and initializer for new. Build scalar or vector allocation and any guarded initialization.) */
#include "ccm1q_raw.h"
extern int cxx_operator_new_access __asm__("DAT_004b8758");
extern SdsNominalRecordCandidate *cxx_operator_new_candidate __asm__("DAT_004b875c");
extern SdsTypeHeaderCandidate *cxx_operator_new_base_path __asm__("DAT_004b8760");
extern int cxx_operator_new_lookup_result __asm__("DAT_004b8764");
extern int cxx_suppress_lifetime_inlining __asm__("DAT_004bd4c0");
extern int cxx_nested_expression_depth __asm__("DAT_004bd6e8");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern SdsNodeCandidate *variable_dimension __asm__("DAT_004bdba8");
extern char str_cannot_instantiate_abstract_clas[] __asm__("s_cannot_instantiate_abstract_clas_004a52c8");
extern char str_storage_class_invalid_in_type_na[] __asm__("s_storage_class_invalid_in_type_na_004a65f0");
extern char str_type_definition_not_allowed_in_t[] __asm__("s_type_definition_not_allowed_in_t_004a6618");
extern char str_const_volatile_illegal_in_new_ty[] __asm__("s_const/volatile_illegal_in_new-ty_004a8544");
extern char str_const_volatile_illegal_in_new_ty_004a8568[] __asm__("s_const/volatile_illegal_in_new-ty_004a8568");
extern char str_new_initializer_invalid_for_arra[] __asm__("s_new-initializer_invalid_for_arra_004a858c");
extern char str_invalid_object_for_allocation[] __asm__("s_invalid_object_for_allocation_004a85b0");
extern int next_token(void) __asm__("FUN_0041a750");
extern int unget_token(void) __asm__("FUN_0041a869");
extern int peek_token(void) __asm__("FUN_0041a8b7");
extern int __cdecl cxx_type_name_follows(void) __asm__("FUN_00432c27");
extern SdsNodeCandidate *__cdecl parse_expression(int parser_flags) __asm__("FUN_00441093");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *operand) __asm__("FUN_004899a0");
extern int __cdecl expect_token(int token) __asm__("FUN_0045519a");
extern int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *storage_class_out, _BYTE *inline_out, _BYTE *linkage_out) __asm__("FUN_00488640");
extern int __cdecl parse_declared_type(SdsTypeHeaderCandidate *specifier_type, SdsTypeHeaderCandidate *declared_type, int declarator_flags) __asm__("FUN_00437ce9");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485d3e");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int value, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl ccm1q_node_construct(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040e67a");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f697");
extern int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char qualifier_mask, int derived_kind_mask) __asm__("FUN_0042fe77");
extern SdsTypeDescriptorCandidate *__cdecl cxx_underlying_class_descriptor(_DWORD *original_type) __asm__("FUN_0042f862");
extern int __cdecl cxx_build_vector_constructor(SdsNodeCandidate *destination_object, SdsTypeHeaderCandidate *type_header, int construction_mode, unsigned int existing_arguments) __asm__("FUN_00427864");
extern SdsNodeCandidate *__cdecl cxx_call_operator_new(SdsNodeCandidate *argument_tree, SdsNominalRecordCandidate *class_record) __asm__("FUN_004606e0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_probe_class_operator_new(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00461194");
extern SdsNodeCandidate *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree) __asm__("FUN_00414a34");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *expression) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040f033");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern char __cdecl cxx_replay_member_access(SdsNominalRecordCandidate *pending_member, SdsNominalRecordCandidate *resolved_member) __asm__("FUN_0040195d");
extern SdsNodeCandidate *__cdecl cxx_build_object_initialization(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *destination_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_0042666b");
extern SdsNodeCandidate *__cdecl cxx_build_default_new_constructor(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *object_address) __asm__("FUN_00427c8a");
extern BOOL __cdecl header_is_void(_BYTE *header_bytes) __asm__("FUN_00485a2e");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int operation, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_conditional(_BYTE *condition, SdsNodeCandidate *first_value, SdsNodeCandidate *second_value) __asm__("FUN_004101bc");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *operand) __asm__("FUN_0048b806");
extern int __cdecl check_const_assignments(int tree) __asm__("FUN_00406bf0");
SdsNodeCandidate *__cdecl cxx_parse_new_expression(int global_scope) __asm__("FUN_0045fb42");

enum { TOKEN_OPEN_PAREN = 13, TOKEN_CLOSE_PAREN = 14, TOKEN_OPEN_BRACKET = 15 };

static SdsNodeCandidate *parse_new_type(SdsTypeHeaderCandidate *object_type, int parenthesized);
static SdsNodeCandidate *parse_new_initializer(SdsTypeHeaderCandidate *object_type);
static SdsNodeCandidate *make_new_size(SdsTypeHeaderCandidate *object_type, int allow_zero);
static SdsNodeCandidate *build_class_allocation(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *placement_arguments, SdsNodeCandidate *initializer, int global_scope);
static SdsNodeCandidate *build_plain_allocation(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *size, SdsNodeCandidate *placement_arguments, SdsNodeCandidate *initializer, int global_scope);

SdsNodeCandidate *__cdecl cxx_parse_new_expression(int global_scope)
{
    SdsNodeCandidate *placement_arguments = nullptr;
    int token = next_token();
    if (token == TOKEN_OPEN_PAREN && !cxx_type_name_follows()) {
        placement_arguments = decay_operand(parse_expression(2));
        expect_token(TOKEN_CLOSE_PAREN);
        token = next_token();
    }

    SdsTypeHeaderCandidate object_type;
    SdsNodeCandidate *size = parse_new_type(&object_type, token == TOKEN_OPEN_PAREN);
    SdsNodeCandidate *initializer = parse_new_initializer(&object_type);

    if (derivation_has_kind8(&object_type) || header_is_function(&object_type)) {
        ccm_raw_template_message(str_invalid_object_for_allocation);
        ccm_header_base_step(&object_type, &object_type);
        if (header_is_function(&object_type))
            ccm_header_base_step(&object_type, &object_type);
    }
    if (type_base_code_is_768(&object_type)) {
        if (size) {
            SdsTypeHeaderCandidate element_type;
            ccm_header_base_step(&object_type, &element_type);
            size = ccm1q_node_construct(74, size, make_new_size(&element_type, 0));
        } else {
            size = make_new_size(&object_type, 1);
        }
    }

    if (!cxx_is_constructed_aggregate(&object_type) && !cxx_is_array_of_constructed_type(&object_type))
        return build_plain_allocation(&object_type, size, placement_arguments, initializer, global_scope);

    if (ccm_qualifier_test(&object_type, 0xc0, 3))
        clear_qualifiers(&object_type, (char)0xc0, 3);
    if (!type_base_code_is_768(&object_type))
        return build_class_allocation(&object_type, placement_arguments, initializer, global_scope);

    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)cxx_underlying_class_descriptor((_DWORD *)&object_type);
    if (owner->flags_08 & 0x8000)
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
    SdsNodeCandidate *result = (SdsNodeCandidate *)cxx_build_vector_constructor(size, &object_type, 1, (unsigned int)placement_arguments);
    if (!result)
        result = cxx_call_operator_new(size, nullptr);
    ccm_header_base_step(&object_type, &object_type);
    make_pointer_type(&object_type, &result->type_header);
    return result;
}

static SdsNodeCandidate *parse_new_type(SdsTypeHeaderCandidate *object_type, int parenthesized)
{
    if (!parenthesized)
        unget_token();

    _BYTE storage_class, inline_specifier;
    SdsTypeHeaderCandidate specifier_type;
    if (parse_type_specifiers(&specifier_type, &storage_class, &inline_specifier, nullptr))
        ccm_raw_template_message(str_type_definition_not_allowed_in_t);
    if (specifier_type.kind_qualifiers & 0xc0)
        ccm_raw_template_message(parenthesized ? str_const_volatile_illegal_in_new_ty : str_const_volatile_illegal_in_new_ty_004a8568);
    if (storage_class || inline_specifier)
        ccm_raw_template_message(str_storage_class_invalid_in_type_na);

    parse_declared_type(&specifier_type, object_type, parenthesized ? 18 : 8);
    if (parenthesized) {
        expect_token(TOKEN_CLOSE_PAREN);
        if (type_base_code_is_768(object_type))
            return variable_dimension;
    } else if (peek_token() == TOKEN_OPEN_BRACKET) {
        copy_words8((unsigned int *)&specifier_type, (const unsigned int *)object_type);
        parse_declared_type(&specifier_type, object_type, 50);
        return variable_dimension;
    }
    return nullptr;
}

static SdsNodeCandidate *parse_new_initializer(SdsTypeHeaderCandidate *object_type)
{
    if (next_token() != TOKEN_OPEN_PAREN) {
        unget_token();
        return nullptr;
    }
    if (next_token() == TOKEN_CLOSE_PAREN)
        return nullptr;

    unget_token();
    ++cxx_nested_expression_depth;
    SdsNodeCandidate *initializer = decay_operand(parse_expression(2));
    --cxx_nested_expression_depth;
    if (type_base_code_is_768(object_type)) {
        ccm_raw_template_message(str_new_initializer_invalid_for_arra);
        initializer = nullptr;
    }
    expect_token(TOKEN_CLOSE_PAREN);
    return initializer;
}

static SdsNodeCandidate *make_new_size(SdsTypeHeaderCandidate *object_type, int allow_zero)
{
    SdsTypeHeaderCandidate *size_type = sizeof_result_type;
    int size = allow_zero ? sizeof_units(object_type) : backend_type_size_bytes(object_type);
    return make_typed_constant(size, size_type);
}

static SdsNodeCandidate *build_class_allocation(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *placement_arguments, SdsNodeCandidate *initializer, int global_scope)
{
    SdsTypeHeaderCandidate pointer_type;
    make_pointer_type(object_type, &pointer_type);
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(object_type);
    if (owner->flags_08 & 0x8000)
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);

    cxx_operator_new_candidate = nullptr;
    SdsNodeCandidate *object_address;
    SdsNodeCandidate *allocation = nullptr;
    SdsNodeCandidate *temporary = nullptr;
    int overload = placement_arguments ? 0 : cxx_probe_class_operator_new(object_type);
    if (placement_arguments || overload > 0 || (overload == 0 && global_scope)) {
        SdsNodeCandidate *arguments = make_new_size(object_type, 0);
        if (placement_arguments)
            arguments = cxx_prepend_call_argument((unsigned int)arguments, (unsigned int)placement_arguments);
        allocation = cxx_call_operator_new(arguments, global_scope ? nullptr : owner);
        allocation = backend_convert_expression_type(allocation, &pointer_type);
        temporary = (SdsNodeCandidate *)make_temporary(&pointer_type);
        allocation = make_assignment(51, temporary, allocation);
        object_address = copy_expression_tree((_DWORD *)temporary);
        cxx_suppress_lifetime_inlining = 0;
    } else {
        /* The constructor supplies allocation when no address is passed. */
        object_address = make_typed_constant(0, &pointer_type);
        cxx_suppress_lifetime_inlining = 1;
        if (cxx_operator_new_candidate) {
            if (cxx_operator_new_lookup_result)
                cxx_report_ambiguous_lookup((int)owner, (int)cxx_operator_new_base_path, 0);
            cxx_check_member_access(cxx_operator_new_candidate, 0, owner, cxx_operator_new_base_path, cxx_operator_new_access, nullptr, 0);
            cxx_replay_member_access(cxx_operator_new_candidate, cxx_operator_new_candidate);
        }
    }

    SdsNodeCandidate *result;
    if (initializer)
        result = cxx_build_object_initialization(object_type, object_address, initializer, 0, 1);
    else
        result = cxx_build_default_new_constructor(object_type, object_address);
    if (!result) {
        if (cxx_suppress_lifetime_inlining) {
            SdsNodeCandidate *arguments = make_new_size(object_type, 0);
            if (placement_arguments)
                arguments = cxx_prepend_call_argument((unsigned int)arguments, (unsigned int)placement_arguments);
            result = cxx_call_operator_new(arguments, global_scope ? nullptr : owner);
        } else {
            result = allocation;
        }
        cxx_suppress_lifetime_inlining = 1;
    }
    if (!header_is_void((_BYTE *)&result->type_header))
        copy_words8((unsigned int *)&result->type_header, (const unsigned int *)&pointer_type);
    if (cxx_suppress_lifetime_inlining) {
        cxx_suppress_lifetime_inlining = 0;
        return result;
    }

    SdsNodeCandidate *value = copy_expression_tree((_DWORD *)temporary);
    result = ccm1q_construct_49_50(49, result, value);
    value = backend_convert_expression_type(copy_expression_tree((_DWORD *)temporary), &pointer_type);
    result = backend_convert_expression_type(result, &pointer_type);
    return make_conditional((_BYTE *)allocation, result, value);
}

static SdsNodeCandidate *build_plain_allocation(SdsTypeHeaderCandidate *object_type, SdsNodeCandidate *size, SdsNodeCandidate *placement_arguments, SdsNodeCandidate *initializer, int global_scope)
{
    if (!size)
        size = make_new_size(object_type, 0);
    if (placement_arguments)
        size = cxx_prepend_call_argument((unsigned int)size, (unsigned int)placement_arguments);
    SdsNominalRecordCandidate *owner = nullptr;
    if (!global_scope && is_struct_or_union_type(object_type))
        owner = (SdsNominalRecordCandidate *)struct_descriptor(object_type);
    SdsNodeCandidate *allocation = cxx_call_operator_new(size, owner);
    if (type_base_code_is_768(object_type))
        ccm_header_base_step(object_type, object_type);
    make_pointer_type(object_type, &allocation->type_header);
    if (!initializer)
        return allocation;

    SdsTypeHeaderCandidate writable_pointer_type, result_type;
    copy_words8((unsigned int *)&writable_pointer_type, (const unsigned int *)&allocation->type_header);
    copy_words8((unsigned int *)&result_type, (const unsigned int *)&writable_pointer_type);
    if (ccm_qualifier_test(object_type, 0xc0, 3)) {
        clear_qualifiers(object_type, (char)0xc0, 3);
        make_pointer_type(object_type, &writable_pointer_type);
        copy_words8((unsigned int *)&allocation->type_header, (const unsigned int *)&writable_pointer_type);
    }

    SdsNodeCandidate *temporary = (SdsNodeCandidate *)make_temporary(&writable_pointer_type);
    allocation = make_assignment(51, temporary, allocation);
    SdsNodeCandidate *condition_value = copy_expression_tree((_DWORD *)temporary);
    SdsNodeCandidate *target = make_indirection(copy_expression_tree((_DWORD *)temporary));
    SdsNodeCandidate *assignment = make_assignment(51, target, initializer);
    SdsNodeCandidate *initialization = ccm1q_construct_49_50(49, assignment, condition_value);
    SdsNodeCandidate *value = backend_convert_expression_type(copy_expression_tree((_DWORD *)temporary), &result_type);
    initialization = (SdsNodeCandidate *)check_const_assignments((int)initialization);
    initialization = backend_convert_expression_type(initialization, &result_type);
    return make_conditional((_BYTE *)allocation, initialization, value);
}
