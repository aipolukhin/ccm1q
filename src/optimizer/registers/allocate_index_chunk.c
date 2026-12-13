#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *index_pool;
int *allocate_index_chunk(int *result_slot)
{
  int chunk;

  *result_slot = bufd_ptrs(index_pool, 256);
  chunk = *result_slot;
  *(unsigned int *)chunk = 0;
  *(unsigned short *)(chunk + 4) = 0;
  return result_slot;
}
