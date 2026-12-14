#include "compiler_abi.h"
#include "memory_options.h"
#include "register_reuse.h"

extern SdsVirtualPool *block_part_pool;

SdsReuseSnapshot *allocate_reuse_snapshot(void)
{
  return (SdsReuseSnapshot *)bufd_ptrs(block_part_pool, sizeof(SdsReuseSnapshot));
}
