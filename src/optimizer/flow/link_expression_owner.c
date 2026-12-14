/* Link an owner at the front of the hash bucket for its expression identity. */
#include "compiler_abi.h"
#include "flow_lists.h"

void link_expression_owner(SdsSourceScopeOwner *owner, unsigned int identity_key)
{
  unsigned int bucket = identity_key % SDS_IDENTITY_HASH_MODULUS;
  owner->next_in_identity_bucket = expression_identity_buckets[bucket];
  expression_identity_buckets[bucket] = owner;
}
