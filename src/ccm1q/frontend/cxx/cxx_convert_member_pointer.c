/* Check assignment compatibility, inheritance representation, and overloaded method addresses before conversion. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern char str_incompatible_type_for_member_p[];
extern char str_multiple_inheritance[];
extern char str_single_inheritance[];
extern char str_virtual_bases[];
extern char str_cannot_convert_member_pointer_of[];
extern char str_incompatible_function_pointers_2[];
extern char *__cdecl diagnostic_context_text(int argument_index);
extern void __cdecl cxx_check_member_function_address(SdsExpression *function_expression, int argument_index, int address_mode);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl types_assignable(unsigned int *target_header, unsigned int *source_header, int mode);
extern char __cdecl report_error_with_text(char *format, int reported_text);
extern char __cdecl report_error_with_two_texts(char *format, int first_text, int second_text);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int __cdecl pointer_targets_compatible(SdsTypeHeader *derived_type, SdsTypeHeader *base_type);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern int __cdecl cxx_bind_member_function(SdsTypeHeader *source_type, SdsTypeHeader *target_type, SdsSymbol *owner);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
SdsExpression *__cdecl cxx_convert_member_pointer(SdsTypeHeader *target_type, SdsExpression *expression, int argument_index);

static int cxx_member_pointer_model(unsigned int class_flags);

SdsExpression *__cdecl cxx_convert_member_pointer(SdsTypeHeader *target_type, SdsExpression *expression, int argument_index)
{
    SdsTypeHeader *expression_type = &expression->type_header;
    if (types_assignable((unsigned int *)target_type, (unsigned int *)expression_type, 16) ||
        (expression->opcode == EXPR_CONSTANT && expression->value_or_left == 0)) {
        if ((expression->opcode == EXPR_SYMBOL || expression->opcode == EXPR_PC_RELATIVE_SYMBOL) &&
            derivation_kind_at(target_type, 1) == 2)
            cxx_check_member_function_address(expression, argument_index, 1);
        return expression;
    }
    if (!derivation_has_kind16(expression_type)) {
        report_error_with_text(str_incompatible_type_for_member_p, (int)diagnostic_context_text(argument_index));
        return 0;
    }

    SdsSymbol *target_owner = (SdsSymbol *)struct_descriptor(target_type);
    SdsSymbol *expression_owner = (SdsSymbol *)struct_descriptor(expression_type);
    if ((target_owner->flags ^ expression_owner->flags) & 0x6000000) {
        char *const model_names[] = {str_single_inheritance, str_multiple_inheritance, str_virtual_bases};
        int target_model = cxx_member_pointer_model(target_owner->flags);
        int expression_model = cxx_member_pointer_model(expression_owner->flags);
        if (expression_model > target_model)
            report_error_with_two_texts(str_cannot_convert_member_pointer_of, (int)model_names[expression_model],
                               (int)model_names[target_model]);
    }

    SdsTypeHeader target_member, expression_member;
    ccm_header_base_step(target_type, &target_member);
    ccm_header_base_step(expression_type, &expression_member);
    if (!(ccm_qualifier_test(&target_member, 0xc0, 3) &&
          types_assignable((unsigned int *)&target_member, (unsigned int *)&expression_member, 32)) &&
        !(types_assignable((unsigned int *)&target_member, (unsigned int *)&expression_member, 9) &&
          pointer_targets_compatible(target_type, expression_type))) {
        if (!header_is_function(&target_member) || !header_is_function(&expression_member) ||
            (expression->opcode != EXPR_SYMBOL && expression->opcode != EXPR_PC_RELATIVE_SYMBOL)) {
            report_error_with_text(str_incompatible_type_for_member_p, (int)diagnostic_context_text(argument_index));
            return 0;
        }

        /* An overloaded method address can select a different symbol for this target type. */
        SdsSymbol *overload = (SdsSymbol *)expression->value_or_left;
        while (overload &&
               !types_assignable((unsigned int *)&overload->type_header, (unsigned int *)&target_member, 9))
            overload = cxx_next_same_name_in_scope(overload, 0);
        if (overload) {
            expression->value_or_left = (unsigned int)overload;
            expression_owner = (SdsSymbol *)struct_descriptor(expression_type);
            cxx_bind_member_function(&target_member, expression_type, expression_owner);
            cxx_check_member_function_address(expression, argument_index, 1);
            return expression;
        }
        report_error_with_text(str_incompatible_function_pointers_2, (int)diagnostic_context_text(argument_index));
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
