/* Allocate 28 bytes from the predecessor pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int bufd_ptrs(void *, int);
extern void *predecessor_pool;
unsigned int *allocate_block28_3c(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(predecessor_pool, 28);
  return allocation_out;
}
