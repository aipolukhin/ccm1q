/* Print each source object's invariant load point and name. */
#include "compiler_abi.h"
extern int lib_printf(const char *, ...);
extern const char *__cdecl format_source_object_name(const SdsSourceScopeOwner *, char *);
extern const char *__cdecl format_load_point_index(unsigned int, char *);
extern SdsSourceScopeOwner *scope_owner_list;
int dump_invariant_load_points(void);

int dump_invariant_load_points(void)
{
    lib_printf("\n\n********************\nInvariant Load Points\n********************\n");
    for (const SdsSourceScopeOwner *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list) {
        char index_buffer[16];
        char name_buffer[256];
        const unsigned int load_point = owner->location_event_index;
        const char *name = format_source_object_name(owner, name_buffer);
        const char *index = format_load_point_index(load_point, index_buffer);
        lib_printf("%s = loadpoint[ %s%s ]\n", index, owner->binding_success_flags & 4 ? "&" : "", name);
    }
    return 0;
}
