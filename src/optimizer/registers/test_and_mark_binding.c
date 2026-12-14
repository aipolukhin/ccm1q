#include "compiler_abi.h"

int test_and_mark_binding(int binding)
{
  const SdsSourceBinding *entry = (const SdsSourceBinding *)binding;
  SdsSourceScopeOwner *owner = entry->scope_or_alias_owner_candidate;
  int bit_before;

  bit_before = owner->binding_success_flags & 0x20;
  owner->binding_success_flags |= 0x20u;
  return bit_before;
}
