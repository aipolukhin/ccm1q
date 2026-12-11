/* 00472f20. Print source object flags, storage or frequency class, and expression. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern int __cdecl lib_fflush(FILE *) __asm__("_fflush");
extern const char *__cdecl print_object_dump_flag(FILE *, int, const char *, const char *) __asm__("FUN_00473348");
extern const char *__cdecl format_source_object_name(const SdsSourceScopeOwnerCandidate *, char *) __asm__("FUN_0047338d");
extern char __cdecl ccm_template_error(const char *) __asm__("FUN_0048e300");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
int dump_source_objects(void) __asm__("FUN_00472f20");

int dump_source_objects(void)
{
    static const char *const storage_names[] = {
        "LR_PARAM1", "LR_PARAM2", "LR_PARAM4", "LR_PARAMF4", "LR_PARAMF8", "LR_PARAMP2", "LR_PARAMP4",
        0, "LR_AUTO1", "LR_AUTO2", "LR_AUTO4", "LR_AUTOF4", "LR_AUTOF8", "LR_AUTOP2", "LR_AUTOP4",
    };
    static const char *const frequency_names[] = { "LR_SIMPLE", "LR_CALL", "LR_COMPLEX", "LR_ADRAUTO" };
    static const struct { unsigned int bit; const char *name; } flags[] = {
        { 4, "VARIANT" }, { 2, "MORTAL" }, { 1, "ARG" }, { 8, "SUBALLOC" }, { 16, "ADDRESS" }, { 32, "ADRAUTO" },
    };
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "*******\nObjects\n*******\n");
    for (const SdsSourceScopeOwnerCandidate *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list_00) {
        lib_fprintf(stream, "   Index %ld:", (long)owner->opaque_ordinal_1c);
        if (owner->membership_index_20 != (unsigned int)-1)
            lib_fprintf(stream, " var_index %ld:", (long)owner->membership_index_20);
        lib_fprintf(stream, " Flags: ");
        const char *separator = "";
        for (unsigned int i = 0; i < sizeof(flags) / sizeof(flags[0]); ++i)
            separator = print_object_dump_flag(stream, owner->binding_success_flags_14 & flags[i].bit,
                                               separator, flags[i].name);
        if (!owner->binding_success_flags_14)
            lib_fprintf(stream, "0");

        char name_buffer[256];
        const char *name = format_source_object_name(owner, name_buffer);
        const unsigned int kind = (unsigned char)owner->source_cost_kind_30;
        if (kind < sizeof(storage_names) / sizeof(storage_names[0]) && storage_names[kind]) {
            lib_fprintf(stream, ", type: %s, savings: %ld,%ld, name=%s\n", storage_names[kind],
                        (long)owner->cost_scale_first_38, (long)owner->cost_scale_second_3c, name);
        } else if (kind >= 0x10 && kind < 0x10 + sizeof(frequency_names) / sizeof(frequency_names[0])) {
            const SdsSourceScopeOwnerCandidate *child = owner->parent_cost_owner_34;
            const long child_index = child ? (long)child->opaque_ordinal_1c : -1;
            lib_fprintf(stream, ", freq_name: %s, child_ndx: %ld, savings: %ld,%ld, name=%s\n",
                        frequency_names[kind - 0x10], child_index, (long)owner->cost_scale_first_38,
                        (long)owner->cost_scale_second_3c, name);
        } else {
            ccm_template_error("show_objects");
        }
        dump_expression_node((int)owner->promotion_expression_0c);
    }
    lib_fprintf(stream, "\n");
    return lib_fflush(stream);
}
