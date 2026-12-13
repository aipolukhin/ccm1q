/* Allocate 8 bytes from the saved token pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *saved_token_pool;
unsigned int *__cdecl allocate_mode_stack_cell(unsigned int *allocation_out);

unsigned int *__cdecl allocate_mode_stack_cell(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(saved_token_pool, 8);
  return allocation_out;
}
