#include "compiler_abi.h"
#include "memory_options.h"

int vfree(char *, unsigned int);
extern SdsVirtualPool *token_storage_pool;
int reset_token_storage_pool(void)
{
  vfree((char *)token_storage_pool, 0);
  return bufd_ptrs(token_storage_pool, 4);
}
