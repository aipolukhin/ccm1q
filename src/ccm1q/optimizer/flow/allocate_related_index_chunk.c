/* Allocate 32 bytes from the object reference pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *object_reference_pool;
unsigned int *__cdecl allocate_related_index_chunk(unsigned int *allocation_out);

unsigned int *__cdecl allocate_related_index_chunk(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(object_reference_pool, 32);
  return allocation_out;
}
