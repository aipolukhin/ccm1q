/* Allocate 16 bytes from the saved token pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *saved_token_pool;
unsigned int *__cdecl allocate_block16(unsigned int *allocation_out);

unsigned int *__cdecl allocate_block16(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(saved_token_pool, 16);
  return allocation_out;
}
