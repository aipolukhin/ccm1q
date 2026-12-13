/* Allocate 28 bytes from the loop pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *loop_pool;
unsigned int *__cdecl allocate_natural_loop(unsigned int *allocation_out);

unsigned int *__cdecl allocate_natural_loop(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(loop_pool, 28);
  return allocation_out;
}
