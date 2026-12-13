/* Look up the variant binding covering the event. */
#include "compiler_abi.h"
extern SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *, unsigned int, int);
int variant_binding_index_at(unsigned int, SdsSourceScopeOwner *);

int variant_binding_index_at(unsigned int event_index, SdsSourceScopeOwner *owner)
{
    const SdsSourceBinding *binding = find_binding_at(owner, event_index, 1);
    return binding ? (int)binding->ordinal_index : -1;
}
