/* Read one cell of the variant definitions table. */
#include "compiler_abi.h"
extern int __cdecl dump_object_in_scope(const SdsSourceScopeOwner *, unsigned int);
extern int __cdecl chkalias(int, int);
unsigned char __cdecl count_variant_definitions(const SdsEventHandleRecord *event, const SdsSourceScopeOwner *owner);

unsigned char __cdecl count_variant_definitions(const SdsEventHandleRecord *event, const SdsSourceScopeOwner *owner)
{
    if (!dump_object_in_scope(owner, event->scope_event_index))
        return 255;
    int count = 0;
    for (const SdsSourceRewriteUse *use = event->first_rewrite_use; use; use = use->next) {
        if (use->alias_class) {
            if (owner->memory_alias_class && chkalias((int)use->alias_class, (int)owner->memory_alias_class))
                ++count;
        } else if (use->owner_identity == owner) {
            count += use->definition_count;
        }
    }
    return count > 254 ? 254 : (unsigned char)count;
}
