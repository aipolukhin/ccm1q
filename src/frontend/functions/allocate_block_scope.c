#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;
unsigned int *allocate_block_scope(unsigned int *output_slot)
{
  unsigned int *record;

  *output_slot = bufd_ptrs(block_part_pool, 28);
  record = (unsigned int *)*output_slot;
  *record = 0;
  record[1] = 0;
  record[2] = 0;
  record[4] = 0;
  return output_slot;
}
