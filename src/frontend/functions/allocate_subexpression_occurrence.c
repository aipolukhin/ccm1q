/* Allocate one SdsSubexpressionOccurrence in the block-local pool. */
#include "compiler_abi.h"
#include "memory_options.h"
#include "subexpression_analysis.h"


extern SdsVirtualPool *tail_merge_pool;

SdsSubexpressionOccurrence **allocate_subexpression_occurrence(SdsSubexpressionOccurrence **slot)
{
  *slot = (SdsSubexpressionOccurrence *)bufd_ptrs(tail_merge_pool, sizeof(**slot));
  return slot;
}
