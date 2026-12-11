/* 004738a1. Read one cell of the variant definitions table. */
#include "ccm1q_raw.h"
extern int __cdecl dump_object_in_scope(const SdsSourceScopeOwnerCandidate *, unsigned int) __asm__("FUN_00473979");
extern int __cdecl chkalias(int, int) __asm__("FUN_00483ea9");
unsigned char __cdecl count_variant_definitions(const SdsEventHandleRecordCandidate *event, const SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_004738a1");

unsigned char __cdecl count_variant_definitions(const SdsEventHandleRecordCandidate *event, const SdsSourceScopeOwnerCandidate *owner)
{
    if (!dump_object_in_scope(owner, event->kind5_boundary_guard_18))
        return 255;
    int count = 0;
    for (const SdsSourceRewriteUseCandidate *use = event->source_rewrite_uses_1c; use; use = use->next) {
        if (use->polymorphic_0c) {
            if (owner->memory_alias_class_28 && chkalias((int)use->polymorphic_0c, (int)owner->memory_alias_class_28))
                ++count;
        } else if (use->owner_identity_10 == owner) {
            count += use->routing_flag_21;
        }
    }
    return count > 254 ? 254 : (unsigned char)count;
}
