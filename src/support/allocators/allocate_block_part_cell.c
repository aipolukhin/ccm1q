/* Allocate 8 bytes from the block part pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *block_part_pool;
unsigned int *__cdecl allocate_block_part_cell(unsigned int *allocation_out);

unsigned int *__cdecl allocate_block_part_cell(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(block_part_pool, 8);
  return allocation_out;
}
