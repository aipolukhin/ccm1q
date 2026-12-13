#include "compiler_abi.h"
#include "memory_options.h"
int __cdecl count_virtual_pool_bytes(const SdsVirtualPoolOptions *pools);

int __cdecl count_virtual_pool_bytes(const SdsVirtualPoolOptions *pools)
{
  unsigned int bytes = 0;

  for (; pools->block_size; ++pools)
  {
    bytes += (pools->block_size + 10u) * pools->buffers_per_set * pools->set_count
             + 10u * pools->set_count + 4u * pools->buffers_per_set + 68u;
  }
  return (int)bytes;
}
