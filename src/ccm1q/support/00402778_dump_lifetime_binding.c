/* 00402778. Describe one lifetime binding, its allocation, and its object expression. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *, ...) __asm__("FID_conflict:_wprintf");
extern int lib_sprintf(char *, const char *, ...) __asm__("_sprintf");
extern int __cdecl print_hex_word(FILE *, int) __asm__("FUN_0048f251");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern const char *__cdecl print_lifetime_flag(const char *, const char *) __asm__("FUN_00402b52");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern const char *register_names[] __asm__("PTR_DAT_004abf78");
int __cdecl dump_lifetime_binding(const SdsSourceBindingCandidate *) __asm__("FUN_00402778");

int __cdecl dump_lifetime_binding(const SdsSourceBindingCandidate *binding)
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
    print_hex_word(&debug_output_file, (int)binding->cost_parent_chain_34);
    const SdsSourceScopeOwnerCandidate *owner = binding->scope_or_alias_owner_candidate;
    if (owner)
        lib_printf(", obj_ndx = %ld", (long)owner->opaque_ordinal_1c);
    lib_printf(", life_ndx = %ld, reg_poss = 0x%lx", (long)binding->ordinal_index_24,
               (unsigned long)binding->opaque_grouping_key_54);

    char kind_buffer[20];
    const unsigned int kind = (unsigned char)binding->cost_kind_31;
    const char *kind_name = kind < sizeof(cost_kind_names) / sizeof(cost_kind_names[0]) ? cost_kind_names[kind] : 0;
    if (!kind_name) {
        lib_sprintf(kind_buffer, "0x%02.2x", (unsigned int)(int)binding->cost_kind_31);
        kind_name = kind_buffer;
    }
    lib_printf("\n\tuses = %ld,%ld, savings = %ld,%ld, rank=%ld, score = %ld, type = %s, length = %ld, flags = ",
               (long)binding->cost_count_38, (long)binding->cost_count_3c,
               (long)binding->cost_scale_40, (long)binding->cost_scale_44,
               (long)binding->surplus_50, (long)binding->surplus_4c, kind_name,
               (long)binding->unsigned_cost_tie_28);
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
    return dump_expression_node((int)owner->promotion_expression_0c);
}
