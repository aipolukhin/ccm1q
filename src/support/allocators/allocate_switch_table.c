#include "compiler_abi.h"

unsigned int bufd_ptrs(void *, int);
extern void *block_part_pool;

SdsSourceBranchTable **allocate_switch_table(SdsSourceBranchTable **output)
{
  *output = (SdsSourceBranchTable *)bufd_ptrs(block_part_pool, sizeof(**output));
  return output;
}
