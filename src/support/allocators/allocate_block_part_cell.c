#include "flow_blocks.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;

void *allocate_block_part_cell(void)
{
  return (void *)bufd_ptrs(block_part_pool, sizeof(SdsDeferredJump));
}
