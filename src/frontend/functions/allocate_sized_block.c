#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *token_storage_pool;
unsigned int *__cdecl allocate_sized_block(int requested_bytes, unsigned int *allocation_out);

unsigned int *__cdecl allocate_sized_block(int requested_bytes, unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(token_storage_pool, requested_bytes);
  return allocation_out;
}
