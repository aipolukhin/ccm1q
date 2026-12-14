/* Retrieve the head of the bucket for the identity modulo 251. */
#include "compiler_abi.h"
#include "flow_lists.h"

SdsSourceScopeOwner *expression_owner_bucket(unsigned int identity_key)
{
  return expression_identity_buckets[identity_key % SDS_IDENTITY_HASH_MODULUS];
}
