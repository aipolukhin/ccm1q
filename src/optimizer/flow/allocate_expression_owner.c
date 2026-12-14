#include "object_uses.h"
#include "flow_lists.h"
#include "memory_options.h"

extern SdsVirtualPool *ccm_owner_pool;

SdsSourceScopeOwner *allocate_expression_owner(void)
{
  SdsSourceScopeOwner *owner = (SdsSourceScopeOwner *)bufd_ptrs(ccm_owner_pool, sizeof(*owner));
  owner->ordinal = (unsigned int)-1;
  owner->membership_index = (unsigned int)-1;
  owner->reserved_owner_index = (unsigned int)-1;
  owner->related_records = 0;
  owner->related_record_mask = 0;
  return owner;
}
