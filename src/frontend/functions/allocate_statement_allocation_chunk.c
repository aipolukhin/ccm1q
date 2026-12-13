#include "compiler_abi.h"
#include "memory_options.h"
#include "statement_allocation.h"

extern SdsVirtualPool *assignment_pool;

SdsStatementAllocationChunk **allocate_statement_allocation_chunk(SdsStatementAllocationChunk **slot)
{
  *slot = (SdsStatementAllocationChunk *)bufd_ptrs(assignment_pool, sizeof(**slot));
  return slot;
}
