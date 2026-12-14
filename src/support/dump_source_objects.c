/* Print source object flags, storage or frequency class, and expression. */
#include "compiler_abi.h"

int lib_fprintf(FILE *, const char *, ...);
int lib_fflush(FILE *);
const char *print_object_dump_flag(FILE *, int, const char *, const char *);
const char *format_source_object_name(const SdsSourceScopeOwner *, char *);
char ccm_template_error(const char *);
int dump_expression_node(int);
extern FILE debug_output_file;
extern SdsSourceScopeOwner *scope_owner_list;
int dump_source_objects(void)
{
    static const char *const storage_names[] = {
        "LR_PARAM1", "LR_PARAM2", "LR_PARAM4", "LR_PARAMF4", "LR_PARAMF8", "LR_PARAMP2", "LR_PARAMP4",
        0, "LR_AUTO1", "LR_AUTO2", "LR_AUTO4", "LR_AUTOF4", "LR_AUTOF8", "LR_AUTOP2", "LR_AUTOP4",
    };
    static const char *const frequency_names[] = { "LR_SIMPLE", "LR_CALL", "LR_COMPLEX", "LR_ADRAUTO" };
    static const struct { unsigned int bit; const char *name; } flags[] = {
        { SDS_OWNER_VARIANT, "VARIANT" }, { SDS_OWNER_MORTAL, "MORTAL" }, { SDS_OWNER_ARGUMENT, "ARG" },
        { SDS_OWNER_SUBALLOCATED, "SUBALLOC" }, { SDS_OWNER_ADDRESS_EXPRESSION, "ADDRESS" }, { SDS_OWNER_AUTO_ADDRESS, "ADRAUTO" },
    };
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "*******\nObjects\n*******\n");
    for (const SdsSourceScopeOwner *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list) {
        lib_fprintf(stream, "   Index %ld:", (long)owner->ordinal);
        if (owner->membership_index != (unsigned int)-1)
            lib_fprintf(stream, " var_index %ld:", (long)owner->membership_index);
        lib_fprintf(stream, " Flags: ");
        const char *separator = "";
        for (unsigned int i = 0; i < sizeof(flags) / sizeof(flags[0]); ++i)
            separator = print_object_dump_flag(stream, owner->owner_flags & flags[i].bit,
                                               separator, flags[i].name);
        if (!owner->owner_flags)
            lib_fprintf(stream, "0");

        char name_buffer[256];
        const char *name = format_source_object_name(owner, name_buffer);
        const unsigned int kind = (unsigned char)owner->source_cost_kind;
        if (kind < sizeof(storage_names) / sizeof(storage_names[0]) && storage_names[kind]) {
            lib_fprintf(stream, ", type: %s, savings: %ld,%ld, name=%s\n", storage_names[kind],
                        (long)owner->first_cost_scale, (long)owner->second_cost_scale, name);
        } else if (kind >= 0x10 && kind < 0x10 + sizeof(frequency_names) / sizeof(frequency_names[0])) {
            const SdsSourceScopeOwner *child = owner->parent_cost_owner;
            const long child_index = child ? (long)child->ordinal : -1;
            lib_fprintf(stream, ", freq_name: %s, child_ndx: %ld, savings: %ld,%ld, name=%s\n",
                        frequency_names[kind - 0x10], child_index, (long)owner->first_cost_scale,
                        (long)owner->second_cost_scale, name);
        } else {
            ccm_template_error("show_objects");
        }
        dump_expression_node((int)owner->promotion_expression);
    }
    lib_fprintf(stream, "\n");
    return lib_fflush(stream);
}
