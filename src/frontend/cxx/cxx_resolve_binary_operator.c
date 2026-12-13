/* Resolves class operands for binary operators, diagnoses conflicting conversions and emits implicit copy assignment when allowed. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int cxx_operator_conversion_mask;
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl convert_by_conversion_operator(int, int, SdsExpression **, unsigned char *);
extern int __cdecl cxx_rank_operator_conversion(SdsSymbol *conversion_member);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_operator_conversion_ambiguity_fo[];
extern char cxx_selected_operator_left_rank;
extern char cxx_selected_operator_right_rank;
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *expression);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int __cdecl cxx_is_class_temporary(const SdsExpression *expression);
extern SdsExpression *__cdecl make_address_of_function(int);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern int __cdecl has_side_effects(int);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);
extern SdsExpression *__cdecl cxx_synthesize_copy_operation(SdsSymbol *descriptor, SdsExpression *destination_object, SdsExpression *source_object, int copy_flags, int assignment_operation);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);
extern int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeader *declared_type);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *derived_type, SdsTypeHeader *base_type);
extern int __cdecl convert_by_constructor(SdsTypeHeader *type_header, unsigned int **, int, unsigned int *);
extern int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeader *left_type, SdsExpression **left_slot, unsigned char *left_reference, SdsTypeHeader *right_type, SdsExpression *right_operand, int restrict_user_conversions);
int __cdecl cxx_resolve_binary_operator(int operator_token, SdsExpression **left_slot, unsigned char *left_reference, SdsExpression **right_slot);

int __cdecl cxx_resolve_binary_operator(int operator_token, SdsExpression **left_slot, unsigned char *left_reference, SdsExpression **right_slot)
{
    SdsTypeDescriptor *left_class;
    SdsTypeDescriptor *right_class;
    SdsTypeDescriptor *ambiguous_class;
    char *ambiguous_class_name;
    SdsTypeDescriptor *left_candidate;
    SdsTypeDescriptor *right_candidate;
    SdsTypeDescriptor *diagnostic_class;
    char *diagnostic_class_name;
    SdsExpression *adjusted_address;
    SdsExpression *left_value;
    SdsExpression *address_temp_copy;
    SdsTypeDescriptor *assignment_class;
    SdsExpression *assignment_value;
    SdsTypeDescriptor *left_conversion_class;
    SdsTypeDescriptor *right_conversion_class;
    SdsTypeDescriptor *left_probe_class;
    SdsTypeDescriptor *right_probe_class;
    SdsTypeDescriptor *left_apply_class;
    SdsTypeDescriptor *right_apply_class;
    SdsExpression *stable_object;
    SdsExpression *original_address;
    SdsExpression *address_temp;
    SdsExpression *address_assignment;
    SdsTypeHeader *comparison_type;
    SdsExpression *copy_source;
    int single_class_operand;
    SdsExpression *derived_address;
    SdsExpression *copy_expression;
    SdsTypeHeader target_type;
    SdsTypeHeader right_type;
    int class_on_right;
    SdsExpression *object_address;
    SdsTypeHeader left_type;
    int has_conversion;
    int saved_conversion_mask;

    if ( *left_reference )
        ccm_header_base_step(&(*left_slot)->type_header, &left_type);
    else
        copy_words8(&left_type, *left_slot);
    if ( is_struct_or_union_type(&left_type) )
    {
        class_on_right = 0;
        single_class_operand = is_struct_or_union_type(&(*right_slot)->type_header) == 0;
    }
    else
    {
        if ( operator_token == TOKEN_ASSIGN || operator_token == TOKEN_LEFT_BRACKET || !is_struct_or_union_type(&(*right_slot)->type_header) )
            return 0;
        class_on_right = 1;
        single_class_operand = 1;
    }
    /* Set the accepted result types of user-defined conversions for this token. */
    cxx_operator_conversion_mask = 0;
    switch ( operator_token )
    {
        case TOKEN_LESS:
        case TOKEN_GREATER:
        case TOKEN_PLUS:
        case TOKEN_MINUS:
        case TOKEN_LESS_EQUAL:
        case TOKEN_GREATER_EQUAL:
        case TOKEN_LOGICAL_AND:
        case TOKEN_LOGICAL_OR:
        case TOKEN_COMMA:
            goto allow_arithmetic_and_pointer;
        case TOKEN_AMPERSAND:
        case TOKEN_PIPE:
        case TOKEN_PERCENT:
        case TOKEN_CARET:
        case TOKEN_SHIFT_LEFT:
        case TOKEN_SHIFT_RIGHT:
            goto allow_integral;
        case TOKEN_STAR:
        case TOKEN_SLASH:
            goto allow_arithmetic;
        case TOKEN_ASSIGN:
        case TOKEN_ADD_ASSIGN:
        case TOKEN_SUBTRACT_ASSIGN:
            cxx_operator_conversion_mask = 16;
allow_arithmetic_and_pointer:
            cxx_operator_conversion_mask |= 6u;
            break;
        case TOKEN_LEFT_BRACKET:
            cxx_operator_conversion_mask = 5;
            break;
        case TOKEN_AND_ASSIGN:
        case TOKEN_OR_ASSIGN:
        case TOKEN_REMAINDER_ASSIGN:
        case TOKEN_XOR_ASSIGN:
        case TOKEN_SHIFT_LEFT_ASSIGN:
        case TOKEN_SHIFT_RIGHT_ASSIGN:
            cxx_operator_conversion_mask = 16;
allow_integral:
            cxx_operator_conversion_mask |= 1u;
            break;
        case TOKEN_MULTIPLY_ASSIGN:
        case TOKEN_DIVIDE_ASSIGN:
            cxx_operator_conversion_mask = 16;
allow_arithmetic:
            cxx_operator_conversion_mask |= 2u;
            break;
        case TOKEN_EQUAL:
        case TOKEN_NOT_EQUAL:
            cxx_operator_conversion_mask |= 0x46u;
            break;
        case TOKEN_ARROW_STAR:
            cxx_operator_conversion_mask = 8;
            break;
        default:
            break;
    }
    saved_conversion_mask = cxx_operator_conversion_mask;
    copy_words8(&right_type, *right_slot);
    has_conversion = 0;
    if ( single_class_operand && operator_token != TOKEN_COMMA )
    {
        if ( class_on_right )
            comparison_type = &left_type;
        else
            comparison_type = &right_type;
        if ( operator_token == TOKEN_LEFT_BRACKET )
        {
            if ( ccm_header_is_integer(comparison_type) )
                cxx_operator_conversion_mask = 4;
            else
                cxx_operator_conversion_mask = header_is_pointer(comparison_type) != 0;
        }
        if ( operator_token == TOKEN_ARROW_STAR )
        {
            if ( class_on_right )
            {
                if ( header_is_pointer(comparison_type)
                    && comparison_type->derivation_count == 1
                    && ((comparison_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_STRUCT || (comparison_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_UNION) )
                {
                    cxx_operator_conversion_mask = 64;
                }
                else
                {
                    cxx_operator_conversion_mask = 0;
                }
            }
            else if ( !derivation_has_kind16(comparison_type) )
            {
                cxx_operator_conversion_mask = 0;
            }
        }
        if ( class_on_right )
        {
            cxx_operator_conversion_mask &= ~0x10u;
            right_class = struct_descriptor(&right_type);
            has_conversion = convert_by_conversion_operator((int)right_class, (int)cxx_rank_operator_conversion, 0, 0);
            cxx_operator_conversion_mask = saved_conversion_mask;
        }
        else
        {
            left_class = struct_descriptor(&left_type);
            has_conversion = convert_by_conversion_operator((int)left_class, (int)cxx_rank_operator_conversion, 0, 0);
        }
    }
    if ( cxx_find_operator_overload(operator_token, &left_type, left_slot, left_reference, &right_type, *right_slot, has_conversion) )
    {
        if ( single_class_operand )
        {
            if ( has_conversion && (cxx_selected_operator_left_rank >= 5 || cxx_selected_operator_right_rank >= 5) )
            {
                if ( class_on_right )
                    ambiguous_class = struct_descriptor(&right_type);
                else
                    ambiguous_class = struct_descriptor(&left_type);
                ambiguous_class_name = cxx_class_name_text((SdsSymbol *)ambiguous_class);
                report_error_with_text(str_operator_conversion_ambiguity_fo, (int)ambiguous_class_name);
            }
        }
        else if ( cxx_selected_operator_left_rank >= 5 && cxx_selected_operator_right_rank >= 5 )
        {
            left_candidate = struct_descriptor(&left_type);
            if ( convert_by_conversion_operator((int)left_candidate, (int)cxx_rank_operator_conversion, 0, 0) )
            {
                cxx_operator_conversion_mask &= ~0x10u;
                right_candidate = struct_descriptor(&right_type);
                if ( convert_by_conversion_operator((int)right_candidate, (int)cxx_rank_operator_conversion, 0, 0) )
                {
                    diagnostic_class = struct_descriptor(&left_type);
                    diagnostic_class_name = cxx_class_name_text((SdsSymbol *)diagnostic_class);
                    report_error_with_text(str_operator_conversion_ambiguity_fo, (int)diagnostic_class_name);
                }
            }
        }
        return 1;
    }
    else if ( operator_token == TOKEN_ASSIGN )
    {
        int assigns_derived = 0;
        if ( types_assignable(&left_type, &right_type, 0)
            || !single_class_operand
            && type_base_code(&right_type) == 10
            && (assigns_derived = pointer_targets_compatible(&right_type, &left_type)) != 0
            || convert_by_constructor(&left_type, (unsigned int **)right_slot, 1, 0) )
        {
            if ( assigns_derived )
            {
                derived_address = cxx_member_address(*right_slot);
                make_pointer_type(&left_type, &target_type);
                adjusted_address = backend_convert_expression_type(derived_address, &target_type);
                *right_slot = make_indirection(adjusted_address);
            }
            /* A synthesized copy assignment evaluates the destination address once. */
            if ( cxx_subobject_requires_copy_assignment(&left_type) )
            {
                copy_source = *right_slot;
                if ( cxx_is_class_temporary(*right_slot) )
                    copy_source = (SdsExpression *)copy_source->high_word_or_right;
                if ( *left_reference )
                {
                    left_value = make_indirection(*left_slot);
                    object_address = make_address_of_function((int)left_value);
                }
                else
                {
                    object_address = cxx_member_address(*left_slot);
                }
                if ( has_side_effects((int)object_address) )
                {
                    address_temp = make_temporary(&object_address->type_header);
                    original_address = object_address;
                    address_temp_copy = copy_expression_tree(&address_temp->type_header.kind_qualifiers);
                    address_assignment = make_assignment(EXPR_ASSIGN, address_temp_copy, original_address);
                    object_address = address_temp;
                }
                else
                {
                    address_assignment = 0;
                }
                stable_object = cxx_copy_stable_object_expression(&object_address->type_header.kind_qualifiers);
                assignment_class = struct_descriptor(&left_type);
                copy_expression = cxx_synthesize_copy_operation((SdsSymbol *)assignment_class, stable_object, copy_source, 0, 1);
                if ( copy_expression )
                {
                    if ( *right_slot == copy_source )
                    {
                        *left_slot = copy_expression;
                    }
                    else
                    {
                        (*right_slot)->high_word_or_right = (unsigned int)copy_expression;
                        *left_slot = *right_slot;
                    }
                    if ( address_assignment )
                        *left_slot = make_comma_expression(EXPR_COMMA, address_assignment, *left_slot);
                    assignment_value = make_indirection(object_address);
                    append_expression_sequence(left_slot, assignment_value);
                    *left_reference = 0;
                    return 1;
                }
                else
                {
                    return 0;
                }
            }
            else
            {
                return 0;
            }
        }
        else
        {
            return 0;
        }
    }
    else
    {
        if ( operator_token == TOKEN_COMMA )
            return 0;
        if ( single_class_operand )
        {
            if ( !has_conversion )
                return 0;
            if ( class_on_right )
            {
                cxx_operator_conversion_mask &= ~0x10u;
                right_conversion_class = struct_descriptor(&right_type);
                convert_by_conversion_operator((int)right_conversion_class, (int)cxx_rank_operator_conversion, right_slot, 0);
            }
            else
            {
                left_conversion_class = struct_descriptor(&left_type);
                convert_by_conversion_operator((int)left_conversion_class, (int)cxx_rank_operator_conversion, left_slot, left_reference);
            }
        }
        else
        {
            left_probe_class = struct_descriptor(&left_type);
            if ( convert_by_conversion_operator((int)left_probe_class, (int)cxx_rank_operator_conversion, 0, 0) )
            {
                cxx_operator_conversion_mask &= ~0x10u;
                right_probe_class = struct_descriptor(&right_type);
                if ( convert_by_conversion_operator((int)right_probe_class, (int)cxx_rank_operator_conversion, 0, 0) )
                {
                    cxx_operator_conversion_mask = saved_conversion_mask;
                    left_apply_class = struct_descriptor(&left_type);
                    convert_by_conversion_operator((int)left_apply_class, (int)cxx_rank_operator_conversion, left_slot, left_reference);
                    cxx_operator_conversion_mask &= ~0x10u;
                    right_apply_class = struct_descriptor(&right_type);
                    convert_by_conversion_operator((int)right_apply_class, (int)cxx_rank_operator_conversion, right_slot, 0);
                }
            }
        }
        return 0;
    }
}
