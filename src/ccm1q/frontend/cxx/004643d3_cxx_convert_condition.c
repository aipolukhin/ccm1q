/* 004643d3 cxx_convert_condition (READ: IDA. Converts a reference, member pointer or class operand for a condition and preserves the value across temporary cleanup when requested. All callers discard EAX.) */
#include "ccm1q_raw.h"
extern void __cdecl cxx_normalize_member_or_constant_operand(SdsNodeCandidate **operand_slot) __asm__("FUN_0042e626");
extern void __cdecl cxx_lower_member_pointer_condition(SdsNodeCandidate **operand_slot) __asm__("FUN_0045d2cd");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int cxx_operator_conversion_mask __asm__("DAT_004b8798");
extern int __cdecl convert_by_conversion_operator(int, int, SdsNodeCandidate **, _BYTE *) __asm__("FUN_004641bc");
extern int __cdecl cxx_rank_operator_conversion(SdsNominalRecordCandidate *conversion_member) __asm__("FUN_004657b5");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **expression_slot, int preserve_value) __asm__("FUN_0043c070");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");

void __cdecl cxx_convert_condition(SdsNodeCandidate **operand_slot, char mode) __asm__("FUN_004643d3");

void __cdecl cxx_convert_condition(SdsNodeCandidate **operand_slot, char mode)
{
    cxx_normalize_member_or_constant_operand(operand_slot);
    SdsTypeHeaderCandidate *operand_type = &(*operand_slot)->type_header;
    if (derivation_has_kind16(operand_type)) {
        cxx_lower_member_pointer_condition(operand_slot);
    } else if (is_struct_or_union_type(operand_type)) {
        SdsTypeDescriptorCandidate *class_descriptor = struct_descriptor(operand_type);
        cxx_operator_conversion_mask = (mode & 1) ? 1 : 6;
        convert_by_conversion_operator((int)class_descriptor, (int)cxx_rank_operator_conversion, operand_slot, nullptr);
    }
    if (cxx_temporaries_pending && (mode & 2))
        cxx_destroy_temporaries(operand_slot, 1);
}
