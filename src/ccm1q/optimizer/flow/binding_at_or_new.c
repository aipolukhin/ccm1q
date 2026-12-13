#include "compiler_abi.h"
extern SdsSourceBinding *__cdecl find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);
extern SdsSourceBinding *__cdecl new_binding_at(SdsSourceScopeOwner *owner, unsigned int raw_context, int list_selector);
SdsSourceBinding *__cdecl binding_at_or_new(SdsSourceScopeOwner *owner, unsigned int position, int selector);

SdsSourceBinding *__cdecl binding_at_or_new(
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
