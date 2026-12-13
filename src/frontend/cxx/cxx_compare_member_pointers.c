/* Normalize compatible pointer operands and lower member-pointer comparisons before generic comparison construction. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsTypeHeader void_type_header;
extern char str_invalid_pointer_comparison[];
extern char str_invalid_member_pointer_compariso[];
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern int __cdecl types_assignable(unsigned int *target_header, unsigned int *source_header, int mode);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *derived_type, SdsTypeHeader *base_type);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern char __cdecl ccm_raw_template_message(char *message);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern SdsExpression *__cdecl cxx_build_member_pointer_comparison(int comparison, SdsExpression *left, SdsExpression *right);
int __cdecl cxx_compare_member_pointers(int comparison, SdsTypeHeader *left_type, SdsExpression **left, SdsTypeHeader *right_type, SdsExpression **right);

static void convert_comparison_operand(SdsExpression **operand, SdsTypeHeader *type, SdsTypeHeader *target_type);

int __cdecl cxx_compare_member_pointers(int comparison, SdsTypeHeader *left_type, SdsExpression **left, SdsTypeHeader *right_type, SdsExpression **right)
{
    if (derivation_has_kind16(left_type) || derivation_has_kind16(right_type)) {
        if (!derivation_has_kind16(left_type)) {
            if ((comparison != 86 && comparison != 87) || !ccm_header_is_integer(left_type) ||
                (*left)->opcode != EXPR_CONSTANT || (*left)->value_or_left) {
                ccm_raw_template_message(str_invalid_member_pointer_compariso);
                *left = make_int_constant(0);
            }
            convert_comparison_operand(left, left_type, right_type);
        } else if (!derivation_has_kind16(right_type)) {
            if ((comparison != 86 && comparison != 87) || !ccm_header_is_integer(right_type) ||
                (*right)->opcode != EXPR_CONSTANT || (*right)->value_or_left) {
                ccm_raw_template_message(str_invalid_member_pointer_compariso);
                *right = make_int_constant(0);
            }
            convert_comparison_operand(right, right_type, left_type);
        } else if (!types_assignable((unsigned int *)left_type, (unsigned int *)right_type, 16)) {
            if (pointer_targets_compatible(left_type, right_type))
                convert_comparison_operand(right, right_type, left_type);
            else if (pointer_targets_compatible(right_type, left_type))
                convert_comparison_operand(left, left_type, right_type);
        }
        *left = cxx_build_member_pointer_comparison(comparison, *left, *right);
        return 1;
    }

    /* Ordinary pointer comparisons continue in the caller after type reconciliation. */
    if (types_assignable((unsigned int *)left_type, (unsigned int *)right_type, 16))
        return 0;
    if (header_is_pointer(left_type)) {
        if (header_is_pointer(right_type)) {
            SdsTypeHeader left_target, right_target;
            ccm_header_base_step(left_type, &left_target);
            ccm_header_base_step(right_type, &right_target);
            if (type_base_code(&left_target) == 10 && type_base_code(&right_target) == 10) {
                if (pointer_targets_compatible(&right_target, &left_target)) {
                    convert_comparison_operand(right, right_type, left_type);
                    return 0;
                }
                if (pointer_targets_compatible(&left_target, &right_target)) {
                    convert_comparison_operand(left, left_type, right_type);
                    return 0;
                }
            }
            make_pointer_type(&void_type_header, left_type);
            copy_words8((unsigned int *)right_type, (const unsigned int *)left_type);
            *left = backend_convert_expression_type(*left, left_type);
            *right = backend_convert_expression_type(*right, right_type);
        } else if (ccm_header_is_integer(right_type)) {
            if ((*right)->opcode != EXPR_CONSTANT || (*right)->value_or_left)
                ccm_raw_template_message(str_invalid_pointer_comparison);
            convert_comparison_operand(right, right_type, left_type);
        }
    } else if (header_is_pointer(right_type) && ccm_header_is_integer(left_type)) {
        if ((*left)->opcode != EXPR_CONSTANT || (*left)->value_or_left)
            ccm_raw_template_message(str_invalid_pointer_comparison);
        convert_comparison_operand(left, left_type, right_type);
    }
    return 0;
}

static void convert_comparison_operand(SdsExpression **operand, SdsTypeHeader *type, SdsTypeHeader *target_type)
{
    *operand = backend_convert_expression_type(*operand, target_type);
    copy_words8((unsigned int *)type, (const unsigned int *)target_type);
}
