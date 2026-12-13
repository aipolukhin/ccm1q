/* Print variant frequencies in ten-event groups. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
extern int __cdecl lib_fflush(FILE *);
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int);
extern const char *__cdecl format_source_object_name(const SdsSourceScopeOwner *, char *);
extern FILE debug_output_file;
extern unsigned int statement_count;
extern SdsSourceScopeOwner *scope_owner_list;
extern char *__cdecl format_frequency_count(unsigned char, char *);
extern unsigned char __cdecl count_variant_definitions(const SdsEventHandleRecord *, const SdsSourceScopeOwner *);
extern unsigned char __cdecl count_variant_uses(const SdsEventHandleRecord *, const SdsSourceScopeOwner *);
int __cdecl dump_variant_frequencies(const SdsSourceFlowBlock *);

int __cdecl dump_variant_frequencies(const SdsSourceFlowBlock *first_block)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "\n*******************\nVariant Frequencies\n*******************\n");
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
            if (owner->membership_index == (unsigned int)-1)
                continue;
            char buffer[256];
            for (unsigned int i = first; i < end; ++i) {
                const SdsEventHandleRecord *event = get_act_handle(i);
                lib_fprintf(stream, "%s,", format_frequency_count(count_variant_definitions(event, owner), buffer));
            }
            lib_fprintf(stream, "   = variant_defs[ %s ]\n", format_source_object_name(owner, buffer));
            for (unsigned int i = first; i < end; ++i) {
                const SdsEventHandleRecord *event = get_act_handle(i);
                lib_fprintf(stream, "%s,", format_frequency_count(count_variant_uses(event, owner), buffer));
            }
            lib_fprintf(stream, "   = variant_uses[ %s ]\n", format_source_object_name(owner, buffer));
            lib_fprintf(stream, "\n");
        }
    }
    return lib_fflush(stream);
}
