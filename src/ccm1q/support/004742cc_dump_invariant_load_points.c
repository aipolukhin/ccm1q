/* 004742cc. Print each source object's invariant load point and name. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *, ...) __asm__("FID_conflict:_wprintf");
extern const char *__cdecl format_source_object_name(const SdsSourceScopeOwnerCandidate *, char *) __asm__("FUN_0047338d");
extern const char *__cdecl format_load_point_index(unsigned int, char *) __asm__("FUN_00474385");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
int dump_invariant_load_points(void) __asm__("FUN_004742cc");

int dump_invariant_load_points(void)
{
    lib_printf("\n\n********************\nInvariant Load Points\n********************\n");
    for (const SdsSourceScopeOwnerCandidate *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list_00) {
        char index_buffer[16];
        char name_buffer[256];
        const unsigned int load_point = owner->location_event_index_18;
        const char *name = format_source_object_name(owner, name_buffer);
        const char *index = format_load_point_index(load_point, index_buffer);
        lib_printf("%s = loadpoint[ %s%s ]\n", index, owner->binding_success_flags_14 & 4 ? "&" : "", name);
    }
    return 0;
}
