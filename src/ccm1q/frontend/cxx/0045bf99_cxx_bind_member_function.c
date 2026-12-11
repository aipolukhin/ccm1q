/* 0045bf99 cxx_bind_member_function (READ: IDA. Prepend the owner derivation, materialize an inline source derivation when present, and copy the remaining table entries.) */
#include "ccm1q_raw.h"
extern int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487afe");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *destination, int count) __asm__("FUN_004297e0");
extern int __cdecl set_derivation_at(int header, int entry, int kind, int payload) __asm__("FUN_0048587c");
extern int __cdecl set_derivation(int header, int entry, int kind, int payload) __asm__("FUN_004858ba");
extern void *__cdecl copy_derivations(void *destination, const void *source, int entry_count) __asm__("FUN_004291b8");
int __cdecl cxx_bind_member_function(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *target_type, SdsNominalRecordCandidate *owner) __asm__("FUN_0045bf99");

int __cdecl cxx_bind_member_function(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *target_type, SdsNominalRecordCandidate *owner)
{
    const int entries_to_copy = derivation_entry_count(source_type);
    target_type->kind_qualifiers = source_type->kind_qualifiers;
    target_type->derivation_count = source_type->derivation_count + 1;
    const unsigned int base_kind = target_type->kind_qualifiers & 0x0f;
    const int is_aggregate = base_kind >= 9 && base_kind <= 12;
    allocate_derivation_table((_DWORD *)&target_type->derivation_table, is_aggregate + target_type->derivation_count);
    target_type->derivation_index = 0;
    set_derivation_at((int)target_type, 0, 16, (int)owner);

    if (source_type->derivation_count && source_type->derivation_index < 0) {
        const int inline_kind = -source_type->derivation_index;
        const int result = set_derivation((int)target_type, 1, inline_kind, 0);
        if (entries_to_copy)
            return (int)copy_derivations(target_type->derivation_table + 2,
                                          source_type->derivation_table, entries_to_copy);
        return result;
    }
    if (entries_to_copy)
        return (int)copy_derivations(target_type->derivation_table + 1,
                                      source_type->derivation_table + source_type->derivation_index,
                                      entries_to_copy);
    return source_type->derivation_count ? source_type->derivation_index : (int)source_type;
}
