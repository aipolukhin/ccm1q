/* Allocate 16 bytes from the block part pool and return the output slot. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;
unsigned int *allocate_block16_pool(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(block_part_pool, 16);
  return allocation_out;
}
