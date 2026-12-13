/* Look up the invariant binding covering the event. */
#include "compiler_abi.h"
extern SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *, unsigned int, int);
int invariant_binding_index_at(unsigned int, SdsSourceScopeOwner *);

int invariant_binding_index_at(unsigned int event_index, SdsSourceScopeOwner *owner)
{
    const SdsSourceBinding *binding = find_binding_at(owner, event_index, 0);
    return binding ? (int)binding->ordinal_index : -1;
}
