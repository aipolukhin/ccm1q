/* Print each type-code or object-use record of an indexed action. */
#include "compiler_abi.h"
extern int lib_printf(const char *, ...);
extern int __cdecl print_hex_word(FILE *, int);
extern FILE debug_output_file;
void __cdecl dump_indexed_action_details(const SdsSourceStatement *);

void __cdecl dump_indexed_action_details(const SdsSourceStatement *statement)
{
    lib_printf("Indexed Action Details: ian=");
    print_hex_word(&debug_output_file, (int)statement);
    lib_printf(", an=");
    print_hex_word(&debug_output_file, (int)statement->action_or_context);
    lib_printf("\n");
    for (const SdsSourceUseRecord *use = statement->first_use; use; use = use->next) {
        if (use->alias_class) {
            lib_printf("\tTypecode=%ld, def=%ld, idef=%ld, use=%ld\n", (long)use->alias_class,
                       (long)(signed char)use->alias_definition_count, (long)use->implicit_alias_definition_count,
                       (long)use->alias_use_count);
            continue;
        }
        const SdsSourceScopeOwner *owner = use->owner_identity;
        lib_printf("\tObjn index=%ld", (long)owner->ordinal);
        lib_printf(", def=%ld, use=%ld, use_def=%ld, def_use=%ld, invar_use=%ld",
                   (long)use->definition_count, (long)use->use_count, (long)use->use_then_definition_count,
                   (long)use->definition_then_use_count, (long)use->multiplicity);
        if (use->record_indices) {
            lib_printf(", def_index=");
            const char *separator = "";
            for (const SdsSourceOwnerIndexChunk *chunk = use->record_indices; chunk; chunk = chunk->next) {
                const unsigned char *start = (const unsigned char *)chunk
                    + __builtin_offsetof(SdsSourceOwnerIndexChunk, first_owner_index);
                for (int i = 0; i < chunk->count; ++i) {
                    long index;
                    __builtin_memcpy(&index, start + i * sizeof(index), sizeof(index));
                    lib_printf("%s%ld", separator, index);
                    separator = ",";
                }
            }
        }
        lib_printf("\n");
    }
}
