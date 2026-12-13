/* Allocate and initialize a source-scope owner. Return the caller's output slot. */
#include "ccm1q_types.h"
#include "memory_options.h"

extern SdsVirtualPool *ccm_owner_pool;
ccm1q_scope_owner_view **ccm_allocate_owner(ccm1q_scope_owner_view **);

ccm1q_scope_owner_view **ccm_allocate_owner(ccm1q_scope_owner_view **output)
{
    ccm1q_scope_owner_view *owner;
    *output=(ccm1q_scope_owner_view *)bufd_ptrs(ccm_owner_pool, sizeof(*owner));
    owner=*output;
    owner->ordinal=0xffffffffu;
    owner->membership=0xffffffffu;
    owner->reserved_owner_index=0xffffffffu;
    owner->related_records=0;
    owner->related_record_mask=0;
    return output;
}
