/* Converts a reference, member pointer or class operand for a condition and preserves the value across temporary cleanup when requested. All callers discard EAX. */
#include "compiler_abi.h"
extern void __cdecl cxx_normalize_member_or_constant_operand(SdsExpression **operand_slot);
extern void __cdecl cxx_lower_member_pointer_condition(SdsExpression **operand_slot);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int cxx_operator_conversion_mask;
extern int __cdecl convert_by_conversion_operator(int, int, SdsExpression **, unsigned char *);
extern int __cdecl cxx_rank_operator_conversion(SdsSymbol *conversion_member);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **expression_slot, int preserve_value);
extern int cxx_temporaries_pending;

void __cdecl cxx_convert_condition(SdsExpression **operand_slot, char mode);

void __cdecl cxx_convert_condition(SdsExpression **operand_slot, char mode)
{
    cxx_normalize_member_or_constant_operand(operand_slot);
    SdsTypeHeader *operand_type = &(*operand_slot)->type_header;
    if (derivation_has_kind16(operand_type)) {
        cxx_lower_member_pointer_condition(operand_slot);
    } else if (is_struct_or_union_type(operand_type)) {
        SdsTypeDescriptor *class_descriptor = struct_descriptor(operand_type);
        cxx_operator_conversion_mask = (mode & 1) ? 1 : 6;
        convert_by_conversion_operator((int)class_descriptor, (int)cxx_rank_operator_conversion, operand_slot, 0);
    }
    if (cxx_temporaries_pending && (mode & 2))
        cxx_destroy_temporaries(operand_slot, 1);
}
