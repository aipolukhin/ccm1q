/* 0045b7dd cxx_convert_member_pointer (READ: IDA. Check assignment compatibility, inheritance representation, and overloaded method addresses before conversion.) */
#include "ccm1q_raw.h"
extern char str_incompatible_type_for_member_p[] __asm__("s_%sincompatible_type_for_member_p_004a80e0");
extern char str_multiple_inheritance[] __asm__("s_multiple_inheritance_004a81a8");
extern char str_single_inheritance[] __asm__("s_single_inheritance_004a81c0");
extern char str_virtual_bases[] __asm__("s_virtual_bases_004a81d8");
extern char str_cannot_convert_member_pointer_of[] __asm__("s_cannot_convert_member_pointer_of_004a821c");
extern char str_incompatible_function_pointers_004a8254[] __asm__("s_%sincompatible_function_pointers_004a8254");
extern char *__cdecl diagnostic_context_text(int argument_index) __asm__("FUN_0040bc27");
extern void __cdecl cxx_check_member_function_address(SdsNodeCandidate *function_expression, int argument_index, int address_mode) __asm__("FUN_0042e775");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl types_assignable(_DWORD *target_header, _DWORD *source_header, int mode) __asm__("FUN_004871ea");
extern char __cdecl report_error_with_text(char *format, int reported_text) __asm__("FUN_0048e270");
extern char __cdecl report_error_with_two_texts(char *format, int first_text, int second_text) __asm__("FUN_0048e2d0");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl pointer_targets_compatible(SdsTypeHeaderCandidate *derived_type, SdsTypeHeaderCandidate *base_type) __asm__("FUN_004156a5");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");
extern int __cdecl cxx_bind_member_function(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *target_type, SdsNominalRecordCandidate *owner) __asm__("FUN_0045bf99");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
SdsNodeCandidate *__cdecl cxx_convert_member_pointer(SdsTypeHeaderCandidate *target_type, SdsNodeCandidate *expression, int argument_index) __asm__("FUN_0045b7dd");

static int cxx_member_pointer_model(unsigned int class_flags);

SdsNodeCandidate *__cdecl cxx_convert_member_pointer(SdsTypeHeaderCandidate *target_type, SdsNodeCandidate *expression, int argument_index)
{
    SdsTypeHeaderCandidate *expression_type = &expression->type_header;
    if (types_assignable((_DWORD *)target_type, (_DWORD *)expression_type, 16) ||
        (expression->opcode == 8 && expression->value_or_left_1c == 0)) {
        if ((expression->opcode == 12 || expression->opcode == 13) &&
            derivation_kind_at(target_type, 1) == 2)
            cxx_check_member_function_address(expression, argument_index, 1);
        return expression;
    }
    if (!derivation_has_kind16(expression_type)) {
        report_error_with_text(str_incompatible_type_for_member_p, (int)diagnostic_context_text(argument_index));
        return nullptr;
    }

    SdsNominalRecordCandidate *target_owner = (SdsNominalRecordCandidate *)struct_descriptor(target_type);
    SdsNominalRecordCandidate *expression_owner = (SdsNominalRecordCandidate *)struct_descriptor(expression_type);
    if ((target_owner->flags_08 ^ expression_owner->flags_08) & 0x6000000) {
        char *const model_names[] = {str_single_inheritance, str_multiple_inheritance, str_virtual_bases};
        int target_model = cxx_member_pointer_model(target_owner->flags_08);
        int expression_model = cxx_member_pointer_model(expression_owner->flags_08);
        if (expression_model > target_model)
            report_error_with_two_texts(str_cannot_convert_member_pointer_of, (int)model_names[expression_model],
                               (int)model_names[target_model]);
    }

    SdsTypeHeaderCandidate target_member, expression_member;
    ccm_header_base_step(target_type, &target_member);
    ccm_header_base_step(expression_type, &expression_member);
    if (!(ccm_qualifier_test(&target_member, 0xc0, 3) &&
          types_assignable((_DWORD *)&target_member, (_DWORD *)&expression_member, 32)) &&
        !(types_assignable((_DWORD *)&target_member, (_DWORD *)&expression_member, 9) &&
          pointer_targets_compatible(target_type, expression_type))) {
        if (!header_is_function(&target_member) || !header_is_function(&expression_member) ||
            (expression->opcode != 12 && expression->opcode != 13)) {
            report_error_with_text(str_incompatible_type_for_member_p, (int)diagnostic_context_text(argument_index));
            return nullptr;
        }

        /* An overloaded method address can select a different symbol for this target type. */
        SdsNominalRecordCandidate *overload = (SdsNominalRecordCandidate *)expression->value_or_left_1c;
        while (overload &&
               !types_assignable((_DWORD *)&overload->type_header_18, (_DWORD *)&target_member, 9))
            overload = cxx_next_same_name_in_scope(overload, 0);
        if (overload) {
            expression->value_or_left_1c = (unsigned int)overload;
            expression_owner = (SdsNominalRecordCandidate *)struct_descriptor(expression_type);
            cxx_bind_member_function(&target_member, expression_type, expression_owner);
            cxx_check_member_function_address(expression, argument_index, 1);
            return expression;
        }
        report_error_with_text(str_incompatible_function_pointers_004a8254, (int)diagnostic_context_text(argument_index));
    }

    return backend_convert_expression_type(expression, target_type);
}

static int cxx_member_pointer_model(unsigned int class_flags)
{
    switch (class_flags & 0x6000000) {
    case 0x2000000:
        return 1;
    case 0x4000000:
        return 2;
    default:
        return 0;
    }
}
