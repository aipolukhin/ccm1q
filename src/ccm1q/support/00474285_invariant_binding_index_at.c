/* 00474285. Look up the invariant binding covering the event. */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *, unsigned int, int) __asm__("FUN_004047fd");
int __cdecl invariant_binding_index_at(unsigned int, SdsSourceScopeOwnerCandidate *) __asm__("FUN_00474285");

int __cdecl invariant_binding_index_at(unsigned int event_index, SdsSourceScopeOwnerCandidate *owner)
{
    const SdsSourceBindingCandidate *binding = find_binding_at(owner, event_index, 0);
    return binding ? (int)binding->ordinal_index_24 : -1;
}
