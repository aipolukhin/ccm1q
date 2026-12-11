/* 004290ea cxx_find_named_base_for_initializer (READ: IDA. Search direct bases in declaration order, descending into each base after comparing its name to the current identifier.) */
#include "ccm1q_raw.h"
extern char identifier_text[] __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl lib_strcmp(const char *left, const char *right) __asm__("_strcmp");
SdsNominalRecordCandidate *__cdecl cxx_find_named_base_for_initializer(SdsNominalRecordCandidate *class_record) __asm__("FUN_004290ea");

SdsNominalRecordCandidate *__cdecl cxx_find_named_base_for_initializer(SdsNominalRecordCandidate *class_record)
{
    /* Inspect each direct base's name before descending into that base. */
    SdsNominalRecordCandidate *entry = next_base_class_record(class_record);
    while (entry) {
        SdsNominalRecordCandidate *base = (SdsNominalRecordCandidate *)ccm_function_descriptor(&entry->type_header_18);
        if (!lib_strcmp(identifier_text, base->name_prefix_30))
            return base;
        SdsNominalRecordCandidate *match = cxx_find_named_base_for_initializer(base);
        if (match)
            return match;
        entry = next_base_class_record(entry);
    }
    return nullptr;
}
