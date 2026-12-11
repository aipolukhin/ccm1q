/* 0046468b cxx_resolve_binary_operator (READ: IDA. Resolves class operands for binary operators, diagnoses conflicting conversions and emits implicit copy assignment when allowed.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int cxx_operator_conversion_mask __asm__("DAT_004b8798");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl convert_by_conversion_operator(int, int, SdsNodeCandidate **, _BYTE *) __asm__("FUN_004641bc");
extern int __cdecl cxx_rank_operator_conversion(SdsNominalRecordCandidate *conversion_member) __asm__("FUN_004657b5");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_operator_conversion_ambiguity_fo[] __asm__("s_operator/conversion_ambiguity_fo_004a8860");
extern char cxx_selected_operator_left_rank __asm__("DAT_004b879c");
extern char cxx_selected_operator_right_rank __asm__("DAT_004b879d");
extern SdsNodeCandidate *__cdecl cxx_member_address(SdsNodeCandidate *expression) __asm__("FUN_0042bf78");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern int __cdecl cxx_is_class_temporary(const SdsNodeCandidate *expression) __asm__("FUN_0043aa66");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_synthesize_copy_operation(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *destination_object, SdsNodeCandidate *source_object, int copy_flags, int assignment_operation) __asm__("FUN_004281c1");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");
extern int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeaderCandidate *declared_type) __asm__("FUN_0041ddeb");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *derived_type, SdsTypeHeaderCandidate *base_type) __asm__("FUN_004156a5");
extern int __cdecl convert_by_constructor(SdsTypeHeaderCandidate *type_header, _DWORD **, int, _DWORD *) __asm__("FUN_00427089");
extern int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeaderCandidate *left_type, SdsNodeCandidate **left_slot, _BYTE *left_reference, SdsTypeHeaderCandidate *right_type, SdsNodeCandidate *right_operand, int restrict_user_conversions) __asm__("FUN_00465026");
int __cdecl cxx_resolve_binary_operator(int operator_token, SdsNodeCandidate **left_slot, _BYTE *left_reference, SdsNodeCandidate **right_slot) __asm__("FUN_0046468b");

int __cdecl cxx_resolve_binary_operator(int operator_token, SdsNodeCandidate **left_slot, _BYTE *left_reference, SdsNodeCandidate **right_slot)
{
    SdsTypeDescriptorCandidate *left_class;
    SdsTypeDescriptorCandidate *right_class;
    SdsTypeDescriptorCandidate *ambiguous_class;
    char *ambiguous_class_name;
    SdsTypeDescriptorCandidate *left_candidate;
    SdsTypeDescriptorCandidate *right_candidate;
    SdsTypeDescriptorCandidate *diagnostic_class;
    char *diagnostic_class_name;
    SdsNodeCandidate *adjusted_address;
    SdsNodeCandidate *left_value;
    SdsNodeCandidate *address_temp_copy;
    SdsTypeDescriptorCandidate *assignment_class;
    SdsNodeCandidate *assignment_value;
    SdsTypeDescriptorCandidate *left_conversion_class;
    SdsTypeDescriptorCandidate *right_conversion_class;
    SdsTypeDescriptorCandidate *left_probe_class;
    SdsTypeDescriptorCandidate *right_probe_class;
    SdsTypeDescriptorCandidate *left_apply_class;
    SdsTypeDescriptorCandidate *right_apply_class;
    SdsNodeCandidate *stable_object;
    SdsNodeCandidate *original_address;
    SdsNodeCandidate *address_temp;
    SdsNodeCandidate *address_assignment;
    SdsTypeHeaderCandidate *comparison_type;
    SdsNodeCandidate *copy_source;
    BOOL single_class_operand;
    SdsNodeCandidate *derived_address;
    SdsNodeCandidate *copy_expression;
    SdsTypeHeaderCandidate target_type;
    SdsTypeHeaderCandidate right_type;
    int class_on_right;
    SdsNodeCandidate *object_address;
    SdsTypeHeaderCandidate left_type;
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
        if ( operator_token == 11 || operator_token == 15 || !is_struct_or_union_type(&(*right_slot)->type_header) )
            return 0;
        class_on_right = 1;
        single_class_operand = 1;
    }
    /* Set the accepted result types of user-defined conversions for this token. */
    cxx_operator_conversion_mask = 0;
    switch ( operator_token )
    {
        case 1:
        case 2:
        case 3:
        case 4:
        case 17:
        case 18:
        case 37:
        case 38:
        case 44:
            goto allow_arithmetic_and_pointer;
        case 5:
        case 6:
        case 9:
        case 10:
        case 33:
        case 34:
            goto allow_integral;
        case 7:
        case 8:
            goto allow_arithmetic;
        case 11:
        case 19:
        case 20:
            cxx_operator_conversion_mask = 16;
allow_arithmetic_and_pointer:
            cxx_operator_conversion_mask |= 6u;
            break;
        case 15:
            cxx_operator_conversion_mask = 5;
            break;
        case 21:
        case 22:
        case 25:
        case 26:
        case 49:
        case 50:
            cxx_operator_conversion_mask = 16;
allow_integral:
            cxx_operator_conversion_mask |= 1u;
            break;
        case 23:
        case 24:
            cxx_operator_conversion_mask = 16;
allow_arithmetic:
            cxx_operator_conversion_mask |= 2u;
            break;
        case 27:
        case 28:
            cxx_operator_conversion_mask |= 0x46u;
            break;
        case 52:
            cxx_operator_conversion_mask = 8;
            break;
        default:
            break;
    }
    saved_conversion_mask = cxx_operator_conversion_mask;
    copy_words8(&right_type, *right_slot);
    has_conversion = 0;
    if ( single_class_operand && operator_token != 44 )
    {
        if ( class_on_right )
            comparison_type = &left_type;
        else
            comparison_type = &right_type;
        if ( operator_token == 15 )
        {
            if ( ccm_header_is_integer(comparison_type) )
                cxx_operator_conversion_mask = 4;
            else
                cxx_operator_conversion_mask = header_is_pointer(comparison_type) != 0;
        }
        if ( operator_token == 52 )
        {
            if ( class_on_right )
            {
                if ( header_is_pointer(comparison_type)
                    && comparison_type->derivation_count == 1
                    && ((comparison_type->kind_qualifiers & 0xF) == 0xA || (comparison_type->kind_qualifiers & 0xF) == 0xC) )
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
            has_conversion = convert_by_conversion_operator((int)right_class, (int)cxx_rank_operator_conversion, nullptr, nullptr);
            cxx_operator_conversion_mask = saved_conversion_mask;
        }
        else
        {
            left_class = struct_descriptor(&left_type);
            has_conversion = convert_by_conversion_operator((int)left_class, (int)cxx_rank_operator_conversion, nullptr, nullptr);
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
                ambiguous_class_name = cxx_class_name_text((SdsNominalRecordCandidate *)ambiguous_class);
                report_error_with_text(str_operator_conversion_ambiguity_fo, (int)ambiguous_class_name);
            }
        }
        else if ( cxx_selected_operator_left_rank >= 5 && cxx_selected_operator_right_rank >= 5 )
        {
            left_candidate = struct_descriptor(&left_type);
            if ( convert_by_conversion_operator((int)left_candidate, (int)cxx_rank_operator_conversion, nullptr, nullptr) )
            {
                cxx_operator_conversion_mask &= ~0x10u;
                right_candidate = struct_descriptor(&right_type);
                if ( convert_by_conversion_operator((int)right_candidate, (int)cxx_rank_operator_conversion, nullptr, nullptr) )
                {
                    diagnostic_class = struct_descriptor(&left_type);
                    diagnostic_class_name = cxx_class_name_text((SdsNominalRecordCandidate *)diagnostic_class);
                    report_error_with_text(str_operator_conversion_ambiguity_fo, (int)diagnostic_class_name);
                }
            }
        }
        return 1;
    }
    else if ( operator_token == 11 )
    {
        int assigns_derived = 0;
        if ( types_assignable(&left_type, &right_type, 0)
            || !single_class_operand
            && type_base_code(&right_type) == 10
            && (assigns_derived = pointer_targets_compatible(&right_type, &left_type)) != 0
            || convert_by_constructor(&left_type, (_DWORD **)right_slot, 1, nullptr) )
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
                    copy_source = (SdsNodeCandidate *)copy_source->value_hi_or_right_20;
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
                    address_assignment = make_assignment(51, address_temp_copy, original_address);
                    object_address = address_temp;
                }
                else
                {
                    address_assignment = nullptr;
                }
                stable_object = cxx_copy_stable_object_expression(&object_address->type_header.kind_qualifiers);
                assignment_class = struct_descriptor(&left_type);
                copy_expression = cxx_synthesize_copy_operation((SdsNominalRecordCandidate *)assignment_class, stable_object, copy_source, 0, 1);
                if ( copy_expression )
                {
                    if ( *right_slot == copy_source )
                    {
                        *left_slot = copy_expression;
                    }
                    else
                    {
                        (*right_slot)->value_hi_or_right_20 = (unsigned int)copy_expression;
                        *left_slot = *right_slot;
                    }
                    if ( address_assignment )
                        *left_slot = ccm1q_construct_49_50(49, address_assignment, *left_slot);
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
        if ( operator_token == 44 )
            return 0;
        if ( single_class_operand )
        {
            if ( !has_conversion )
                return 0;
            if ( class_on_right )
            {
                cxx_operator_conversion_mask &= ~0x10u;
                right_conversion_class = struct_descriptor(&right_type);
                convert_by_conversion_operator((int)right_conversion_class, (int)cxx_rank_operator_conversion, right_slot, nullptr);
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
            if ( convert_by_conversion_operator((int)left_probe_class, (int)cxx_rank_operator_conversion, nullptr, nullptr) )
            {
                cxx_operator_conversion_mask &= ~0x10u;
                right_probe_class = struct_descriptor(&right_type);
                if ( convert_by_conversion_operator((int)right_probe_class, (int)cxx_rank_operator_conversion, nullptr, nullptr) )
                {
                    cxx_operator_conversion_mask = saved_conversion_mask;
                    left_apply_class = struct_descriptor(&left_type);
                    convert_by_conversion_operator((int)left_apply_class, (int)cxx_rank_operator_conversion, left_slot, left_reference);
                    cxx_operator_conversion_mask &= ~0x10u;
                    right_apply_class = struct_descriptor(&right_type);
                    convert_by_conversion_operator((int)right_apply_class, (int)cxx_rank_operator_conversion, right_slot, nullptr);
                }
            }
        }
        return 0;
    }
}
