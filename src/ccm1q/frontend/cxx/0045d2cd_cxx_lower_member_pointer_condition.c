/* 0045d2cd cxx_lower_member_pointer_condition (READ: IDA. Clones the member-pointer operand and gives it the leading field type of its function or data member-pointer representation. The eventual callers discard EAX.) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_address_type __asm__("DAT_004a8078");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_offset_type __asm__("DAT_004a8090");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");

void __cdecl cxx_lower_member_pointer_condition(SdsNodeCandidate **operand_slot) __asm__("FUN_0045d2cd");

void __cdecl cxx_lower_member_pointer_condition(SdsNodeCandidate **operand_slot)
{
    SdsTypeHeaderCandidate *storage_type;
    if (derivation_kind_at(&(*operand_slot)->type_header, 1) == 2)
        storage_type = &cxx_member_function_pointer_address_type;
    else
        storage_type = &cxx_member_data_pointer_offset_type;

    const SdsNominalRecordCandidate *const *storage_record =
            (const SdsNominalRecordCandidate *const *)ccm_function_descriptor(storage_type);
    const SdsNominalRecordCandidate *record = *storage_record;
    *operand_slot = backend_copy_expression_node(*operand_slot);
    copy_words8(&(*operand_slot)->type_header.kind_qualifiers,
                                          (_DWORD *)&record->type_header_18.kind_qualifiers);
}
