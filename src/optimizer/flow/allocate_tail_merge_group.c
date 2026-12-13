/* Allocate 12 bytes from the tail merge pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *tail_merge_pool;
unsigned int *__cdecl allocate_tail_merge_group(unsigned int *allocation_out);

unsigned int *__cdecl allocate_tail_merge_group(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(tail_merge_pool, 12);
  return allocation_out;
}
