#include "compiler_abi.h"
extern unsigned int bufd_ptrs(void *, int);
extern void *ccm1q_ref_block_part_pool;
SdsSpillBookkeeping **allocate_spill_record(SdsSpillBookkeeping **output)
{
  *output = (SdsSpillBookkeeping *)bufd_ptrs(ccm1q_ref_block_part_pool, 24);
  return output;
}
