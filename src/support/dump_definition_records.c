/* Print each source object's definition records in list order. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
extern int __cdecl lib_fflush(FILE *);
extern FILE debug_output_file;
extern SdsSourceScopeOwner *scope_owner_list;
int dump_definition_records(void);

int dump_definition_records(void)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "***********\nDefinitions\n***********\n");
    for (const SdsSourceScopeOwner *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list) {
        for (const SdsSourceRelatedRecord *record = owner->related_records; record; record = record->next) {
            const SdsSymbol *symbol = owner->source_analysis_or_payload;
            lib_fprintf(stream, "\tIndex: %ld, %sObject index: %ld, name=%s\n", (long)record->record_index,
                        record->is_free ? "(Free) " : "", (long)owner->ordinal, symbol->name);
        }
    }
    lib_fprintf(stream, "\n");
    return lib_fflush(stream);
}
