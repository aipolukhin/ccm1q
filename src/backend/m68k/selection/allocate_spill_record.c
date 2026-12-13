#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;
SdsSpillBookkeeping **allocate_spill_record(SdsSpillBookkeeping **output)
{
  *output = (SdsSpillBookkeeping *)bufd_ptrs(block_part_pool, 24);
  return output;
}
