/* Allocate 8 bytes from the saved token pool and return the output slot. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *saved_token_pool;
unsigned int *allocate_mode_stack_cell(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(saved_token_pool, 8);
  return allocation_out;
}
