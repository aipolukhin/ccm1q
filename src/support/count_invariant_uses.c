/* Read one cell of the invariant uses table. */
#include "compiler_abi.h"
extern int __cdecl dump_object_in_scope(const SdsSourceScopeOwner *, unsigned int);
unsigned char __cdecl count_invariant_uses(const SdsEventHandleRecord *event, const SdsSourceScopeOwner *owner);

unsigned char __cdecl count_invariant_uses(const SdsEventHandleRecord *event, const SdsSourceScopeOwner *owner)
{
    if (!dump_object_in_scope(owner, event->scope_event_index))
        return 255;
    int count = 0;
    for (const SdsSourceRewriteUse *use = event->first_rewrite_use; use; use = use->next) {
        if (!use->alias_class && use->owner_identity == owner)
            count += use->multiplicity;
    }
    return count > 254 ? 254 : (unsigned char)count;
}
