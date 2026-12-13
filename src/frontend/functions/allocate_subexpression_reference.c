/* Allocate one SdsSubexpressionReference in the block-local pool. */
#include "compiler_abi.h"
#include "memory_options.h"
#include "subexpression_analysis.h"


extern SdsVirtualPool *tail_merge_pool;

SdsSubexpressionReference **allocate_subexpression_reference(SdsSubexpressionReference **slot)
{
  *slot = (SdsSubexpressionReference *)bufd_ptrs(tail_merge_pool, sizeof(**slot));
  return slot;
}
