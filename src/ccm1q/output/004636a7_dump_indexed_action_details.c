/* 004636a7. Print each type-code or object-use record of an indexed action. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *, ...) __asm__("FID_conflict:_wprintf");
extern int __cdecl print_hex_word(FILE *, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
void __cdecl dump_indexed_action_details(const SdsSourceStatementCandidate *) __asm__("FUN_004636a7");

void __cdecl dump_indexed_action_details(const SdsSourceStatementCandidate *statement)
{
    lib_printf("Indexed Action Details: ian=");
    print_hex_word(&debug_output_file, (int)statement);
    lib_printf(", an=");
    print_hex_word(&debug_output_file, (int)statement->action_or_phase_payload_10);
    lib_printf("\n");
    for (const SdsSourceUseRecordCandidate *use = statement->use_head_1c; use; use = use->next) {
        if (use->polymorphic_0c) {
            lib_printf("\tTypecode=%ld, def=%ld, idef=%ld, use=%ld\n", (long)use->polymorphic_0c,
                       (long)(signed char)use->class_definition_count_26, (long)use->class_use_counter_27,
                       (long)use->class_use_counter_25);
            continue;
        }
        const SdsSourceScopeOwnerCandidate *owner = use->owner_identity_10;
        lib_printf("\tObjn index=%ld", (long)owner->opaque_ordinal_1c);
        lib_printf(", def=%ld, use=%ld, use_def=%ld, def_use=%ld, invar_use=%ld",
                   (long)use->routing_flag_21, (long)use->routing_flag_20, (long)use->routing_flag_22,
                   (long)use->definition_then_use_count_23, (long)use->multiplicity_24);
        if (use->record_indices_1c) {
            lib_printf(", def_index=");
            const char *separator = "";
            for (const SdsSourceOwnerIndexChunkCandidate *chunk = use->record_indices_1c; chunk; chunk = chunk->next) {
                const unsigned char *start = (const unsigned char *)chunk
                    + __builtin_offsetof(SdsSourceOwnerIndexChunkCandidate, first_owner_index_08);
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
