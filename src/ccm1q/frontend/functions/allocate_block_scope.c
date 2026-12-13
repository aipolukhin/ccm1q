#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_block_part_pool;
unsigned int *__cdecl allocate_block_scope(unsigned int *output_slot);

unsigned int *__cdecl allocate_block_scope(unsigned int *output_slot)
{
  unsigned int *record;

  *output_slot = bufd_ptrs(ccm1q_ref_block_part_pool, 28);
  record = (unsigned int *)*output_slot;
  *record = 0;
  record[1] = 0;
  record[2] = 0;
  record[4] = 0;
  return output_slot;
}
