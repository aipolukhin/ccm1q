#include "compiler_abi.h"
extern SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);
extern SdsSourceBinding *new_binding_at(SdsSourceScopeOwner *owner, unsigned int raw_context, int list_selector);
SdsSourceBinding *binding_at_or_new(SdsSourceScopeOwner *owner, unsigned int position, int selector);

SdsSourceBinding *binding_at_or_new(
        SdsSourceScopeOwner *owner,
        unsigned int position,
        int selector)
{
  SdsSourceBinding *found;

  found = find_binding_at(owner, position, selector);
  if ( !found )
    return new_binding_at(owner, position, selector);
  return found;
}
