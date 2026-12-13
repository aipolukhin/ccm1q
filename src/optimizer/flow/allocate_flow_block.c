#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_block_part_pool;
extern unsigned int __cdecl clear_quad_block(unsigned int *);
extern unsigned int __cdecl clear_quad(unsigned int *);
unsigned int *__cdecl allocate_flow_block(unsigned int *output_slot);

unsigned int *__cdecl allocate_flow_block(unsigned int *output_slot)
{
  unsigned int *block;

  *output_slot = bufd_ptrs(ccm1q_ref_block_part_pool, 144);
  block = (unsigned int *)*output_slot;
  block[15] = -1;
  block[35] = 0;
  block[22] = 1;
  block[34] = 0;
  block[24] = 0;
  block[8] = 0;
  clear_quad_block(block + 25);
  clear_quad(block + 29);
  block[16] = 0;
  block[17] = 0;
  block[11] = 0;
  block[18] = -1;
  return output_slot;
}
