/* Allocate 128 bytes from the member pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *member_pool;
unsigned int *__cdecl allocate_loop_members_chunk(unsigned int *allocation_out);

unsigned int *__cdecl allocate_loop_members_chunk(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(member_pool, 128);
  return allocation_out;
}
