/* 0047405b. Print invariant lifetimes in ten-event groups. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern int __cdecl lib_fflush(FILE *) __asm__("_fflush");
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int) __asm__("FUN_00449627");
extern const char *__cdecl format_source_object_name(const SdsSourceScopeOwnerCandidate *, char *) __asm__("FUN_0047338d");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern char *__cdecl format_lifetime_binding_index(int, char *) __asm__("FUN_00473fc7");
extern int __cdecl invariant_binding_index_at(unsigned int, SdsSourceScopeOwnerCandidate *) __asm__("FUN_00474285");
int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlockCandidate *) __asm__("FUN_0047405b");

int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlockCandidate *first_block)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "\n*******************\nInvariant Lifetimes\n*******************\n");
    for (unsigned int first = first_block->statement_head_18->statement_index_18;
         first < statement_count; first += 10) {
        const unsigned int end = statement_count - first < 10 ? statement_count : first + 10;
        lib_fprintf(stream, "\n");
        for (unsigned int i = first; i < end; ++i)
            lib_fprintf(stream, "%8ld", (long)i);
        lib_fprintf(stream, "\n");
        for (unsigned int i = first; i < end; ++i)
            lib_fprintf(stream, "    ====");
        lib_fprintf(stream, "\n");

        for (SdsSourceScopeOwnerCandidate *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list_00) {
            char buffer[256];
            for (unsigned int i = first; i < end; ++i) {
                const SdsEventHandleRecordCandidate *event = get_act_handle(i);
                lib_fprintf(stream, "%s,", format_lifetime_binding_index(invariant_binding_index_at(event->kind5_boundary_guard_18, owner), buffer));
            }
            const char *name = format_source_object_name(owner, buffer);
            lib_fprintf(stream, "   = invariant_lives[ %s%s ]\n", owner->membership_index_20 != (unsigned int)-1 ? "&" : "", name);
        }
    }
    return lib_fflush(stream);
}
