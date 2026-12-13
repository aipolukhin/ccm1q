#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *action_part_pool;
unsigned int *allocate_action_bytes(unsigned int *result_slot, int byte_count)
{
  *result_slot = bufd_ptrs(action_part_pool, byte_count);
  return result_slot;
}
