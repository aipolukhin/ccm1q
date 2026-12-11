/* 00473476. Print each source object's definition records in list order. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern int __cdecl lib_fflush(FILE *) __asm__("_fflush");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
int dump_definition_records(void) __asm__("FUN_00473476");

int dump_definition_records(void)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "***********\nDefinitions\n***********\n");
    for (const SdsSourceScopeOwnerCandidate *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list_00) {
        for (const SdsSourceRelatedRecordCandidate *record = owner->related_records_50; record; record = record->next) {
            const SdsNominalRecordCandidate *symbol = owner->source_analysis_or_payload_24;
            lib_fprintf(stream, "\tIndex: %ld, %sObject index: %ld, name=%s\n", (long)record->record_index_04,
                        record->status_14 ? "(Free) " : "", (long)owner->opaque_ordinal_1c, symbol->name_prefix_30);
        }
    }
    lib_fprintf(stream, "\n");
    return lib_fflush(stream);
}
