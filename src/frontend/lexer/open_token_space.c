#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *token_storage_pool;
extern SdsVirtualPoolOptions *virtual_pool_options;
void fatal_definition_pool_limit(void);
void open_pools(void);
void open_token_space(void)
{
  token_storage_pool = vopen(&virtual_pool_options[SDS_POOL_TOKEN], fatal_definition_pool_limit);
  open_pools();
}
