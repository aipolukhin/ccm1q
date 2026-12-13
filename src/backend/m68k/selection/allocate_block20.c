#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;
SdsReuseEntry **allocate_block20(SdsReuseEntry **output)
{
  *output = (SdsReuseEntry *)bufd_ptrs(block_part_pool, sizeof(**output));
  return output;
}
