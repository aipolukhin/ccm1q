/* Allocate 12 bytes from the block part pool and return the output slot. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;
unsigned int *allocate_pending_goto(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(block_part_pool, 12);
  return allocation_out;
}
