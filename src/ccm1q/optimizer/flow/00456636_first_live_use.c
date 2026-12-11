/* 00456636. Find the first use linked to a statement and marked live. */
#include "ccm1q_raw.h"

int *__cdecl first_live_use(_DWORD *definition) __asm__("FUN_00456636");

int *__cdecl first_live_use(_DWORD *definition)
{
    if (!definition[1] && *(_BYTE *)(definition[3] + 36) == 7)
        return nullptr;
    SdsSourceRewriteUseCandidate *use = (SdsSourceRewriteUseCandidate *)definition[7];
    for (; use; use = use->next)
    {
        if (!use->polymorphic_0c && use->owner_identity_10 && use->routing_flag_21)
            return (int *)use;
    }
    return nullptr;
}
