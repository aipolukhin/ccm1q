#include "compiler_abi.h"
extern unsigned int bufd_ptrs(void *, int);
extern void *ccm1q_ref_block_part_pool;
SdsReuseEntry **allocate_block20(SdsReuseEntry **output)
{
  *output = (SdsReuseEntry *)bufd_ptrs(ccm1q_ref_block_part_pool, sizeof(**output));
  return output;
}
