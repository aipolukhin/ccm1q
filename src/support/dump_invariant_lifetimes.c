/* Print invariant lifetimes in ten-event groups. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
extern int __cdecl lib_fflush(FILE *);
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int);
extern const char *__cdecl format_source_object_name(const SdsSourceScopeOwner *, char *);
extern FILE debug_output_file;
extern unsigned int statement_count;
extern SdsSourceScopeOwner *scope_owner_list;
extern char *__cdecl format_lifetime_binding_index(int, char *);
extern int __cdecl invariant_binding_index_at(unsigned int, SdsSourceScopeOwner *);
int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlock *);

int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlock *first_block)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "\n*******************\nInvariant Lifetimes\n*******************\n");
    for (unsigned int first = first_block->first_statement->statement_index;
         first < statement_count; first += 10) {
        const unsigned int end = statement_count - first < 10 ? statement_count : first + 10;
        lib_fprintf(stream, "\n");
        for (unsigned int i = first; i < end; ++i)
            lib_fprintf(stream, "%8ld", (long)i);
        lib_fprintf(stream, "\n");
        for (unsigned int i = first; i < end; ++i)
            lib_fprintf(stream, "    ====");
        lib_fprintf(stream, "\n");

        for (SdsSourceScopeOwner *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list) {
            char buffer[256];
            for (unsigned int i = first; i < end; ++i) {
                const SdsEventHandleRecord *event = get_act_handle(i);
                lib_fprintf(stream, "%s,", format_lifetime_binding_index(invariant_binding_index_at(event->scope_event_index, owner), buffer));
            }
            const char *name = format_source_object_name(owner, buffer);
            lib_fprintf(stream, "   = invariant_lives[ %s%s ]\n", owner->membership_index != (unsigned int)-1 ? "&" : "", name);
        }
    }
    return lib_fflush(stream);
}
