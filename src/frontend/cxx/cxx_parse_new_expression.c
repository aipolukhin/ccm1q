/* Parse an optional placement list, type and initializer for new. Build scalar or vector allocation and any guarded initialization. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int cxx_operator_new_access;
extern SdsSymbol *cxx_operator_new_candidate;
extern SdsTypeHeader *cxx_operator_new_base_path;
extern int cxx_operator_new_lookup_result;
extern int cxx_suppress_lifetime_inlining;
extern int cxx_nested_expression_depth;
extern SdsTypeHeader *sizeof_result_type;
extern SdsExpression *variable_dimension;
extern char str_cannot_instantiate_abstract_clas[];
extern char str_storage_class_invalid_in_type_na[];
extern char str_type_definition_not_allowed_in_t[];
extern char str_const_volatile_illegal_in_new_ty[];
extern char str_const_volatile_illegal_in_new_ty_2[];
extern char str_new_initializer_invalid_for_arra[];
extern char str_invalid_object_for_allocation[];
extern int next_token(void);
extern int unget_token(void);
extern int peek_token(void);
extern int __cdecl cxx_type_name_follows(void);
extern SdsExpression *__cdecl parse_expression(int parser_flags);
extern SdsExpression *__cdecl decay_operand(SdsExpression *operand);
extern int __cdecl expect_token(int token);
extern int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *storage_class_out, unsigned char *inline_out, unsigned char *linkage_out);
extern int __cdecl parse_declared_type(SdsTypeHeader *specifier_type, SdsTypeHeader *declared_type, int declarator_flags);
extern char __cdecl ccm_raw_template_message(char *message);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl base_type_is_array(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_typed_constant(unsigned int value, SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_binary_expression(int operation, SdsExpression *left, SdsExpression *right);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type_header);
extern int __cdecl cxx_is_array_of_constructed_type(SdsTypeHeader *type_header);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char qualifier_mask, int derived_kind_mask);
extern SdsTypeDescriptor *__cdecl cxx_underlying_class_descriptor(unsigned int *original_type);
extern int __cdecl cxx_build_vector_constructor(SdsExpression *destination_object, SdsTypeHeader *type_header, int construction_mode, unsigned int existing_arguments);
extern SdsExpression *__cdecl cxx_call_operator_new(SdsExpression *argument_tree, SdsSymbol *class_record);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_probe_class_operator_new(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_prepend_call_argument(unsigned int new_argument, unsigned int argument_tree);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *expression);
extern SdsExpression *__cdecl make_assignment(int operation, SdsExpression *left, SdsExpression *right);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern char __cdecl cxx_replay_member_access(SdsSymbol *pending_member, SdsSymbol *resolved_member);
extern SdsExpression *__cdecl cxx_build_object_initialization(SdsTypeHeader *object_type, SdsExpression *destination_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);
extern SdsExpression *__cdecl cxx_build_default_new_constructor(SdsTypeHeader *object_type, SdsExpression *object_address);
extern int __cdecl header_is_void(unsigned char *header_bytes);
extern SdsExpression *__cdecl make_comma_expression(int operation, SdsExpression *left, SdsExpression *right);
extern SdsExpression *__cdecl make_conditional(unsigned char *condition, SdsExpression *first_value, SdsExpression *second_value);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *operand);
extern int __cdecl check_const_assignments(int tree);
SdsExpression *__cdecl cxx_parse_new_expression(int global_scope);

enum { TOKEN_OPEN_PAREN = 13, TOKEN_CLOSE_PAREN = 14, TOKEN_OPEN_BRACKET = 15 };

static SdsExpression *parse_new_type(SdsTypeHeader *object_type, int parenthesized);
static SdsExpression *parse_new_initializer(SdsTypeHeader *object_type);
static SdsExpression *make_new_size(SdsTypeHeader *object_type, int allow_zero);
static SdsExpression *build_class_allocation(SdsTypeHeader *object_type, SdsExpression *placement_arguments, SdsExpression *initializer, int global_scope);
static SdsExpression *build_plain_allocation(SdsTypeHeader *object_type, SdsExpression *size, SdsExpression *placement_arguments, SdsExpression *initializer, int global_scope);

SdsExpression *__cdecl cxx_parse_new_expression(int global_scope)
{
    SdsExpression *placement_arguments = 0;
    int token = next_token();
    if (token == TOKEN_OPEN_PAREN && !cxx_type_name_follows()) {
        placement_arguments = decay_operand(parse_expression(2));
        expect_token(TOKEN_CLOSE_PAREN);
        token = next_token();
    }

    SdsTypeHeader object_type;
    SdsExpression *size = parse_new_type(&object_type, token == TOKEN_OPEN_PAREN);
    SdsExpression *initializer = parse_new_initializer(&object_type);

    if (derivation_has_kind8(&object_type) || header_is_function(&object_type)) {
        ccm_raw_template_message(str_invalid_object_for_allocation);
        ccm_header_base_step(&object_type, &object_type);
        if (header_is_function(&object_type))
            ccm_header_base_step(&object_type, &object_type);
    }
    if (base_type_is_array(&object_type)) {
        if (size) {
            SdsTypeHeader element_type;
            ccm_header_base_step(&object_type, &element_type);
            size = make_binary_expression(EXPR_MULTIPLY, size, make_new_size(&element_type, 0));
        } else {
            size = make_new_size(&object_type, 1);
        }
    }

    if (!cxx_is_constructed_aggregate(&object_type) && !cxx_is_array_of_constructed_type(&object_type))
        return build_plain_allocation(&object_type, size, placement_arguments, initializer, global_scope);

    if (ccm_qualifier_test(&object_type, 0xc0, 3))
        clear_qualifiers(&object_type, (char)0xc0, 3);
    if (!base_type_is_array(&object_type))
        return build_class_allocation(&object_type, placement_arguments, initializer, global_scope);

    SdsSymbol *owner = (SdsSymbol *)cxx_underlying_class_descriptor((unsigned int *)&object_type);
    if (owner->flags & 0x8000)
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
    SdsExpression *result = (SdsExpression *)cxx_build_vector_constructor(size, &object_type, 1, (unsigned int)placement_arguments);
    if (!result)
        result = cxx_call_operator_new(size, 0);
    ccm_header_base_step(&object_type, &object_type);
    make_pointer_type(&object_type, &result->type_header);
    return result;
}

static SdsExpression *parse_new_type(SdsTypeHeader *object_type, int parenthesized)
{
    if (!parenthesized)
        unget_token();

    unsigned char storage_class, inline_specifier;
    SdsTypeHeader specifier_type;
    if (parse_type_specifiers(&specifier_type, &storage_class, &inline_specifier, 0))
        ccm_raw_template_message(str_type_definition_not_allowed_in_t);
    if (specifier_type.kind_qualifiers & 0xc0)
        ccm_raw_template_message(parenthesized ? str_const_volatile_illegal_in_new_ty : str_const_volatile_illegal_in_new_ty_2);
    if (storage_class || inline_specifier)
        ccm_raw_template_message(str_storage_class_invalid_in_type_na);

    parse_declared_type(&specifier_type, object_type, parenthesized ? 18 : 8);
    if (parenthesized) {
        expect_token(TOKEN_CLOSE_PAREN);
        if (base_type_is_array(object_type))
            return variable_dimension;
    } else if (peek_token() == TOKEN_OPEN_BRACKET) {
        copy_words8((unsigned int *)&specifier_type, (const unsigned int *)object_type);
        parse_declared_type(&specifier_type, object_type, 50);
        return variable_dimension;
    }
    return 0;
}

static SdsExpression *parse_new_initializer(SdsTypeHeader *object_type)
{
    if (next_token() != TOKEN_OPEN_PAREN) {
        unget_token();
        return 0;
    }
    if (next_token() == TOKEN_CLOSE_PAREN)
        return 0;

    unget_token();
    ++cxx_nested_expression_depth;
    SdsExpression *initializer = decay_operand(parse_expression(2));
    --cxx_nested_expression_depth;
    if (base_type_is_array(object_type)) {
        ccm_raw_template_message(str_new_initializer_invalid_for_arra);
        initializer = 0;
    }
    expect_token(TOKEN_CLOSE_PAREN);
    return initializer;
}

static SdsExpression *make_new_size(SdsTypeHeader *object_type, int allow_zero)
{
    SdsTypeHeader *size_type = sizeof_result_type;
    int size = allow_zero ? sizeof_units(object_type) : backend_type_size_bytes(object_type);
    return make_typed_constant(size, size_type);
}

static SdsExpression *build_class_allocation(SdsTypeHeader *object_type, SdsExpression *placement_arguments, SdsExpression *initializer, int global_scope)
{
    SdsTypeHeader pointer_type;
    make_pointer_type(object_type, &pointer_type);
    SdsSymbol *owner = (SdsSymbol *)struct_descriptor(object_type);
    if (owner->flags & 0x8000)
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);

    cxx_operator_new_candidate = 0;
    SdsExpression *object_address;
    SdsExpression *allocation = 0;
    SdsExpression *temporary = 0;
    int overload = placement_arguments ? 0 : cxx_probe_class_operator_new(object_type);
    if (placement_arguments || overload > 0 || (overload == 0 && global_scope)) {
        SdsExpression *arguments = make_new_size(object_type, 0);
        if (placement_arguments)
            arguments = cxx_prepend_call_argument((unsigned int)arguments, (unsigned int)placement_arguments);
        allocation = cxx_call_operator_new(arguments, global_scope ? 0 : owner);
        allocation = backend_convert_expression_type(allocation, &pointer_type);
        temporary = (SdsExpression *)make_temporary(&pointer_type);
        allocation = make_assignment(EXPR_ASSIGN, temporary, allocation);
        object_address = copy_expression_tree((unsigned int *)temporary);
        cxx_suppress_lifetime_inlining = 0;
    } else {
        /* The constructor supplies allocation when no address is passed. */
        object_address = make_typed_constant(0, &pointer_type);
        cxx_suppress_lifetime_inlining = 1;
        if (cxx_operator_new_candidate) {
            if (cxx_operator_new_lookup_result)
                cxx_report_ambiguous_lookup((int)owner, (int)cxx_operator_new_base_path, 0);
            cxx_check_member_access(cxx_operator_new_candidate, 0, owner, cxx_operator_new_base_path, cxx_operator_new_access, 0, 0);
            cxx_replay_member_access(cxx_operator_new_candidate, cxx_operator_new_candidate);
        }
    }

    SdsExpression *result;
    if (initializer)
        result = cxx_build_object_initialization(object_type, object_address, initializer, 0, 1);
    else
        result = cxx_build_default_new_constructor(object_type, object_address);
    if (!result) {
        if (cxx_suppress_lifetime_inlining) {
            SdsExpression *arguments = make_new_size(object_type, 0);
            if (placement_arguments)
                arguments = cxx_prepend_call_argument((unsigned int)arguments, (unsigned int)placement_arguments);
            result = cxx_call_operator_new(arguments, global_scope ? 0 : owner);
        } else {
            result = allocation;
        }
        cxx_suppress_lifetime_inlining = 1;
    }
    if (!header_is_void((unsigned char *)&result->type_header))
        copy_words8((unsigned int *)&result->type_header, (const unsigned int *)&pointer_type);
    if (cxx_suppress_lifetime_inlining) {
        cxx_suppress_lifetime_inlining = 0;
        return result;
    }

    SdsExpression *value = copy_expression_tree((unsigned int *)temporary);
    result = make_comma_expression(EXPR_COMMA, result, value);
    value = backend_convert_expression_type(copy_expression_tree((unsigned int *)temporary), &pointer_type);
    result = backend_convert_expression_type(result, &pointer_type);
    return make_conditional((unsigned char *)allocation, result, value);
}

static SdsExpression *build_plain_allocation(SdsTypeHeader *object_type, SdsExpression *size, SdsExpression *placement_arguments, SdsExpression *initializer, int global_scope)
{
    if (!size)
        size = make_new_size(object_type, 0);
    if (placement_arguments)
        size = cxx_prepend_call_argument((unsigned int)size, (unsigned int)placement_arguments);
    SdsSymbol *owner = 0;
    if (!global_scope && is_struct_or_union_type(object_type))
        owner = (SdsSymbol *)struct_descriptor(object_type);
    SdsExpression *allocation = cxx_call_operator_new(size, owner);
    if (base_type_is_array(object_type))
        ccm_header_base_step(object_type, object_type);
    make_pointer_type(object_type, &allocation->type_header);
    if (!initializer)
        return allocation;

    SdsTypeHeader writable_pointer_type, result_type;
    copy_words8((unsigned int *)&writable_pointer_type, (const unsigned int *)&allocation->type_header);
    copy_words8((unsigned int *)&result_type, (const unsigned int *)&writable_pointer_type);
    if (ccm_qualifier_test(object_type, 0xc0, 3)) {
        clear_qualifiers(object_type, (char)0xc0, 3);
        make_pointer_type(object_type, &writable_pointer_type);
        copy_words8((unsigned int *)&allocation->type_header, (const unsigned int *)&writable_pointer_type);
    }

    SdsExpression *temporary = (SdsExpression *)make_temporary(&writable_pointer_type);
    allocation = make_assignment(EXPR_ASSIGN, temporary, allocation);
    SdsExpression *condition_value = copy_expression_tree((unsigned int *)temporary);
    SdsExpression *target = make_indirection(copy_expression_tree((unsigned int *)temporary));
    SdsExpression *assignment = make_assignment(EXPR_ASSIGN, target, initializer);
    SdsExpression *initialization = make_comma_expression(EXPR_COMMA, assignment, condition_value);
    SdsExpression *value = backend_convert_expression_type(copy_expression_tree((unsigned int *)temporary), &result_type);
    initialization = (SdsExpression *)check_const_assignments((int)initialization);
    initialization = backend_convert_expression_type(initialization, &result_type);
    return make_conditional((unsigned char *)allocation, initialization, value);
}
