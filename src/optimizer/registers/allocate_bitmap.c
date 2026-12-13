#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *bitmap_pool;
unsigned int *allocate_bitmap(unsigned int *result_slot, int words)
{
  *result_slot = bufd_ptrs(bitmap_pool, 4 * words - 4 + 12);
  return result_slot;
}
