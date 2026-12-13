#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *token_storage_pool;
unsigned int *allocate_sized_block(int requested_bytes, unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(token_storage_pool, requested_bytes);
  return allocation_out;
}
