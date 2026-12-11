/* 00473d04. Read one cell of the invariant uses table. */
#include "ccm1q_raw.h"
extern int __cdecl dump_object_in_scope(const SdsSourceScopeOwnerCandidate *, unsigned int) __asm__("FUN_00473979");
unsigned char __cdecl count_invariant_uses(const SdsEventHandleRecordCandidate *event, const SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00473d04");

unsigned char __cdecl count_invariant_uses(const SdsEventHandleRecordCandidate *event, const SdsSourceScopeOwnerCandidate *owner)
{
    if (!dump_object_in_scope(owner, event->kind5_boundary_guard_18))
        return 255;
    int count = 0;
    for (const SdsSourceRewriteUseCandidate *use = event->source_rewrite_uses_1c; use; use = use->next) {
        if (!use->polymorphic_0c && use->owner_identity_10 == owner)
            count += use->multiplicity_24;
    }
    return count > 254 ? 254 : (unsigned char)count;
}
