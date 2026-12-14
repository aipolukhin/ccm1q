#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *token_storage_pool;
int reset_token_storage_pool(void)
{
  vfree(token_storage_pool, 0);
  return bufd_ptrs(token_storage_pool, 4);
}
