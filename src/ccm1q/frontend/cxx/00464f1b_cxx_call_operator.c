/* 00464f1b cxx_call_operator (READ: IDA. Resolves operator() and diagnoses a competing conversion to a function pointer for the same object.) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern int cxx_operator_conversion_mask __asm__("DAT_004b8798");
extern int __cdecl cxx_find_operator_overload(int operator_token, SdsTypeHeaderCandidate *left_type, SdsNodeCandidate **left_slot, _BYTE *left_reference, SdsTypeHeaderCandidate *right_type, SdsNodeCandidate *right_operand, int restrict_user_conversions) __asm__("FUN_00465026");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl convert_by_conversion_operator(int, int, SdsNodeCandidate **, _BYTE *) __asm__("FUN_004641bc");
extern int __cdecl cxx_rank_operator_conversion(SdsNominalRecordCandidate *conversion_member) __asm__("FUN_004657b5");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_operator_conversion_ambiguity_fo[] __asm__("s_operator/conversion_ambiguity_fo_004a8860");

int __cdecl cxx_call_operator(SdsNodeCandidate **callee_slot, _BYTE *callee_reference) __asm__("FUN_00464f1b");

int __cdecl cxx_call_operator(SdsNodeCandidate **callee_slot, _BYTE *callee_reference)
{
    SdsTypeHeaderCandidate callee_type;
    SdsTypeHeaderCandidate *declared_type = &(*callee_slot)->type_header;
    if (*callee_reference)
        ccm_header_base_step(declared_type, &callee_type);
    else
        copy_words8(&callee_type.kind_qualifiers, &declared_type->kind_qualifiers);
    if (!is_struct_or_union_type(&callee_type))
        return 0;

    /* Try operator() and separately test conversion to a function pointer. */
    cxx_operator_conversion_mask = 32;
    int found_call_operator = cxx_find_operator_overload(13, &callee_type, callee_slot,
                                              callee_reference, &callee_type, nullptr, 0);
    SdsTypeDescriptorCandidate *callee_class = struct_descriptor(&callee_type);
    SdsNodeCandidate **conversion_slot = found_call_operator ? nullptr : callee_slot;
    int found_conversion = convert_by_conversion_operator((int)callee_class, (int)cxx_rank_operator_conversion,
                                             conversion_slot, callee_reference);
    if (found_call_operator && found_conversion) {
        callee_class = struct_descriptor(&callee_type);
        char *class_name = cxx_class_name_text((SdsNominalRecordCandidate *)callee_class);
        report_error_with_text(str_operator_conversion_ambiguity_fo, (int)class_name);
    }
    return found_call_operator;
}
