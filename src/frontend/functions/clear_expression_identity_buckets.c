#include "compiler_abi.h"
#include "flow_lists.h"
int clear_expression_identity_buckets();

int clear_expression_identity_buckets()
{
  int result;
  int i;

  for ( i = 0; i < SDS_IDENTITY_HASH_CAPACITY; ++i )
  {
    result = i;
    expression_identity_buckets[i] = 0;
  }
  return result;
}
