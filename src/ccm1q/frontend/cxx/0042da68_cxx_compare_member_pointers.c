/* 0042da68 cxx_compare_member_pointers (READ: IDA. Normalize compatible pointer operands and lower member-pointer comparisons before generic comparison construction.) */
#include "ccm1q_raw.h"
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern char str_invalid_pointer_comparison[] __asm__("s_invalid_pointer_comparison_004a5708");
extern char str_invalid_member_pointer_compariso[] __asm__("s_invalid_member_pointer_compariso_004a5748");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern int __cdecl types_assignable(_DWORD *target_header, _DWORD *source_header, int mode) __asm__("FUN_004871ea");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *derived_type, SdsTypeHeaderCandidate *base_type) __asm__("FUN_004156a5");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl cxx_build_member_pointer_comparison(int comparison, SdsNodeCandidate *left, SdsNodeCandidate *right) __asm__("FUN_0045c48a");
int __cdecl cxx_compare_member_pointers(int comparison, SdsTypeHeaderCandidate *left_type, SdsNodeCandidate **left, SdsTypeHeaderCandidate *right_type, SdsNodeCandidate **right) __asm__("FUN_0042da68");

static void convert_comparison_operand(SdsNodeCandidate **operand, SdsTypeHeaderCandidate *type, SdsTypeHeaderCandidate *target_type);

int __cdecl cxx_compare_member_pointers(int comparison, SdsTypeHeaderCandidate *left_type, SdsNodeCandidate **left, SdsTypeHeaderCandidate *right_type, SdsNodeCandidate **right)
{
    if (derivation_has_kind16(left_type) || derivation_has_kind16(right_type)) {
        if (!derivation_has_kind16(left_type)) {
            if ((comparison != 86 && comparison != 87) || !ccm_header_is_integer(left_type) ||
                (*left)->opcode != 8 || (*left)->value_or_left_1c) {
                ccm_raw_template_message(str_invalid_member_pointer_compariso);
                *left = make_int_constant(0);
            }
            convert_comparison_operand(left, left_type, right_type);
        } else if (!derivation_has_kind16(right_type)) {
            if ((comparison != 86 && comparison != 87) || !ccm_header_is_integer(right_type) ||
                (*right)->opcode != 8 || (*right)->value_or_left_1c) {
                ccm_raw_template_message(str_invalid_member_pointer_compariso);
                *right = make_int_constant(0);
            }
            convert_comparison_operand(right, right_type, left_type);
        } else if (!types_assignable((_DWORD *)left_type, (_DWORD *)right_type, 16)) {
            if (pointer_targets_compatible(left_type, right_type))
                convert_comparison_operand(right, right_type, left_type);
            else if (pointer_targets_compatible(right_type, left_type))
                convert_comparison_operand(left, left_type, right_type);
        }
        *left = cxx_build_member_pointer_comparison(comparison, *left, *right);
        return 1;
    }

    /* Ordinary pointer comparisons continue in the caller after type reconciliation. */
    if (types_assignable((_DWORD *)left_type, (_DWORD *)right_type, 16))
        return 0;
    if (header_is_pointer(left_type)) {
        if (header_is_pointer(right_type)) {
            SdsTypeHeaderCandidate left_target, right_target;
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
            make_pointer_type(&ccm1q_ref_004b4b40, left_type);
            copy_words8((unsigned int *)right_type, (const unsigned int *)left_type);
            *left = backend_convert_expression_type(*left, left_type);
            *right = backend_convert_expression_type(*right, right_type);
        } else if (ccm_header_is_integer(right_type)) {
            if ((*right)->opcode != 8 || (*right)->value_or_left_1c)
                ccm_raw_template_message(str_invalid_pointer_comparison);
            convert_comparison_operand(right, right_type, left_type);
        }
    } else if (header_is_pointer(right_type) && ccm_header_is_integer(left_type)) {
        if ((*left)->opcode != 8 || (*left)->value_or_left_1c)
            ccm_raw_template_message(str_invalid_pointer_comparison);
        convert_comparison_operand(left, left_type, right_type);
    }
    return 0;
}

static void convert_comparison_operand(SdsNodeCandidate **operand, SdsTypeHeaderCandidate *type, SdsTypeHeaderCandidate *target_type)
{
    *operand = backend_convert_expression_type(*operand, target_type);
    copy_words8((unsigned int *)type, (const unsigned int *)target_type);
}
