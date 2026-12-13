/* Link an owner at the front of the hash bucket for its expression identity. */
#include "compiler_abi.h"
#include "flow_lists.h"
int __cdecl ccm_insert_identity_owner(int owner_record, unsigned int identity_key);

int __cdecl ccm_insert_identity_owner(int owner_record, unsigned int identity_key)
{
  SdsSourceScopeOwner *owner = (SdsSourceScopeOwner *)owner_record;
  unsigned int bucket = identity_key % SDS_IDENTITY_HASH_MODULUS;
  owner->next_in_identity_bucket = expression_identity_buckets[bucket];
  expression_identity_buckets[bucket] = owner;
  return owner_record;
}
