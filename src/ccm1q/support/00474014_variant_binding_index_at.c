/* 00474014. Look up the variant binding covering the event. */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *, unsigned int, int) __asm__("FUN_004047fd");
int __cdecl variant_binding_index_at(unsigned int, SdsSourceScopeOwnerCandidate *) __asm__("FUN_00474014");

int __cdecl variant_binding_index_at(unsigned int event_index, SdsSourceScopeOwnerCandidate *owner)
{
    const SdsSourceBindingCandidate *binding = find_binding_at(owner, event_index, 1);
    return binding ? (int)binding->ordinal_index_24 : -1;
}
