/* Describe one lifetime binding, its allocation, and its object expression. */
#include "compiler_abi.h"
extern int lib_printf(const char *, ...);
extern int lib_sprintf(char *, const char *, ...);
extern int __cdecl print_hex_word(FILE *, int);
extern int __cdecl dump_expression_node(int);
extern const char *__cdecl print_lifetime_flag(const char *, const char *);
extern FILE debug_output_file;
extern const char *register_names[];
int __cdecl dump_lifetime_binding(const SdsSourceBinding *);

int __cdecl dump_lifetime_binding(const SdsSourceBinding *binding)
{
    static const char *const cost_kind_names[] = {
        "LR_PARAM1", "LR_PARAM2", "LR_PARAM4", "LR_PARAMF4", "LR_PARAMF8", "LR_PARAMP2", "LR_PARAMP4", 0,
        "LR_AUTO1", "LR_AUTO2", "LR_AUTO4", "LR_AUTOF4", "LR_AUTOF8", "LR_AUTOP2", "LR_AUTOP4", 0,
        "LR_SIMPLE", "LR_CALL", "LR_COMPLEX", "LR_ADRAUTO",
    };
    static const struct { unsigned int bit; const char *name; } flags[] = {
        { 1, "LF_ALLOC" }, { 2, "LF_MOVED" }, { 4, "LF_ORDERED" }, { 16, "LF_INCOMBO" },
        { 8, "LF_COMBO" }, { 64, "LF_INCOMMON" }, { 32, "LF_COMMON" },
    };
    print_hex_word(&debug_output_file, (int)binding);
    lib_printf(": child = ");
    print_hex_word(&debug_output_file, (int)binding->cost_parent_chain);
    const SdsSourceScopeOwner *owner = binding->scope_or_alias_owner_candidate;
    if (owner)
        lib_printf(", obj_ndx = %ld", (long)owner->ordinal);
    lib_printf(", life_ndx = %ld, reg_poss = 0x%lx", (long)binding->ordinal_index,
               (unsigned long)binding->grouping_key);

    char kind_buffer[20];
    const unsigned int kind = (unsigned char)binding->cost_kind;
    const char *kind_name = kind < sizeof(cost_kind_names) / sizeof(cost_kind_names[0]) ? cost_kind_names[kind] : 0;
    if (!kind_name) {
        lib_sprintf(kind_buffer, "0x%02.2x", (unsigned int)(int)binding->cost_kind);
        kind_name = kind_buffer;
    }
    lib_printf("\n\tuses = %ld,%ld, savings = %ld,%ld, rank=%ld, score = %ld, type = %s, length = %ld, flags = ",
               (long)binding->occurrence_count, (long)binding->weighted_occurrence_count,
               (long)binding->occurrence_scale, (long)binding->weighted_occurrence_scale,
               (long)binding->ranking_benefit, (long)binding->estimated_benefit, kind_name,
               (long)binding->unsigned_cost_tie);
    if (!binding->binding_flags)
        lib_printf("0");
    const char *separator = "";
    for (unsigned int i = 0; i < sizeof(flags) / sizeof(flags[0]); ++i) {
        if (binding->binding_flags & flags[i].bit)
            separator = print_lifetime_flag(separator, flags[i].name);
    }
    lib_printf("\n");
    if (binding->binding_flags & 1) {
        if (binding->location_class == 'a')
            lib_printf("\tclass = SC_REG, reg = %s", register_names[binding->location_value]);
        else
            lib_printf("\tclass = SC_AUTO, offset = %ld", (long)binding->location_value);
    }
    return dump_expression_node((int)owner->promotion_expression);
}
