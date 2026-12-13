#include "compiler_abi.h"
#include "memory_options.h"

extern void *token_storage_pool;
char *vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit);
extern SdsVirtualPoolOptions *virtual_pool_options;
void fatal_definition_pool_limit(void);
int open_pools(void);
int open_token_space(void)
{
  token_storage_pool = (void *)vopen(virtual_pool_options, fatal_definition_pool_limit);
  return open_pools();
}
