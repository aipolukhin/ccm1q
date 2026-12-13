#include "compiler_abi.h"
#include "statement_allocation.h"

unsigned int bufd_ptrs(void *pool, int bytes);
extern void *assignment_pool;

SdsStatementAllocationChunk **allocate_statement_allocation_chunk(SdsStatementAllocationChunk **slot)
{
  *slot = (SdsStatementAllocationChunk *)bufd_ptrs(assignment_pool, sizeof(**slot));
  return slot;
}
