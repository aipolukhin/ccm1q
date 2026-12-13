/* Allocate 32 bytes from the tail merge pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *tail_merge_pool;
unsigned int *__cdecl allocate_tail_match(unsigned int *allocation_out);

unsigned int *__cdecl allocate_tail_match(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(tail_merge_pool, 32);
  return allocation_out;
}
