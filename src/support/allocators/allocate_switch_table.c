#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;

SdsSourceBranchTable **allocate_switch_table(SdsSourceBranchTable **output)
{
  *output = (SdsSourceBranchTable *)bufd_ptrs(block_part_pool, sizeof(**output));
  return output;
}
