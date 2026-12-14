#include "compiler_abi.h"

int test_and_mark_binding(int binding)
{
  const SdsSourceBinding *entry = (const SdsSourceBinding *)binding;
  SdsSourceScopeOwner *owner = entry->scope_or_alias_owner_candidate;
  int bit_before;

  bit_before = owner->owner_flags & SDS_OWNER_AUTO_ADDRESS;
  owner->owner_flags |= SDS_OWNER_AUTO_ADDRESS;
  return bit_before;
}
