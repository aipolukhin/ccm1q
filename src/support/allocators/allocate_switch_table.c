/* Allocate 88 bytes from the block part pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int bufd_ptrs(void *, int);
extern void *block_part_pool;
unsigned int *allocate_switch_table(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(block_part_pool, 88);
  return allocation_out;
}
