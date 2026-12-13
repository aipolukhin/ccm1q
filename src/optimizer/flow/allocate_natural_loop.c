/* Allocate 28 bytes from the loop pool and return the output slot. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *loop_pool;
unsigned int *allocate_natural_loop(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(loop_pool, 28);
  return allocation_out;
}
