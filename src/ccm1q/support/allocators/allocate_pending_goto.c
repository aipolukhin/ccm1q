/* Allocate 12 bytes from the block part pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *block_part_pool;
unsigned int *__cdecl allocate_pending_goto(unsigned int *allocation_out);

unsigned int *__cdecl allocate_pending_goto(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(block_part_pool, 12);
  return allocation_out;
}
