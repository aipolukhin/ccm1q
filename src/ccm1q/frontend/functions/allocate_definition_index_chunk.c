/* Allocate 1016 bytes from the assignment pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *assignment_pool;
unsigned int *__cdecl allocate_definition_index_chunk(unsigned int *allocation_out);

unsigned int *__cdecl allocate_definition_index_chunk(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(assignment_pool, 1016);
  return allocation_out;
}
