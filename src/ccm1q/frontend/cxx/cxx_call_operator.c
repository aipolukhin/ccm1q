/* Resolves operator() and diagnoses a competing conversion to a function pointer for the same object. */
#include "compiler_abi.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern int cxx_operator_conversion_mask;
extern int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeader *left_type, SdsExpression **left_slot, unsigned char *left_reference, SdsTypeHeader *right_type, SdsExpression *right_operand, int restrict_user_conversions);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl convert_by_conversion_operator(int, int, SdsExpression **, unsigned char *);
extern int __cdecl cxx_rank_operator_conversion(SdsSymbol *conversion_member);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_operator_conversion_ambiguity_fo[];

int __cdecl cxx_call_operator(SdsExpression **callee_slot, unsigned char *callee_reference);

int __cdecl cxx_call_operator(SdsExpression **callee_slot, unsigned char *callee_reference)
{
    SdsTypeHeader callee_type;
    SdsTypeHeader *declared_type = &(*callee_slot)->type_header;
    if (*callee_reference)
        ccm_header_base_step(declared_type, &callee_type);
    else
        copy_words8(&callee_type.kind_qualifiers, &declared_type->kind_qualifiers);
    if (!is_struct_or_union_type(&callee_type))
        return 0;

    /* Try operator() and separately test conversion to a function pointer. */
    cxx_operator_conversion_mask = 32;
    int found_call_operator = cxx_find_operator_overload(13, &callee_type, callee_slot,
                                              callee_reference, &callee_type, 0, 0);
    SdsTypeDescriptor *callee_class = struct_descriptor(&callee_type);
    SdsExpression **conversion_slot = found_call_operator ? 0 : callee_slot;
    int found_conversion = convert_by_conversion_operator((int)callee_class, (int)cxx_rank_operator_conversion,
                                             conversion_slot, callee_reference);
    if (found_call_operator && found_conversion) {
        callee_class = struct_descriptor(&callee_type);
        char *class_name = cxx_class_name_text((SdsSymbol *)callee_class);
        report_error_with_text(str_operator_conversion_ambiguity_fo, (int)class_name);
    }
    return found_call_operator;
}
