/* Allocate 32 bytes from the object reference pool and return the output slot. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *object_reference_pool;
unsigned int *allocate_related_index_chunk(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(object_reference_pool, 32);
  return allocation_out;
}
