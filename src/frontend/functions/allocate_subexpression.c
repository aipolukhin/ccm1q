/* Allocate one SdsSubexpression in the block-local pool. */
#include "compiler_abi.h"
#include "memory_options.h"
#include "subexpression_analysis.h"


extern SdsVirtualPool *tail_merge_pool;

SdsSubexpression **allocate_subexpression(SdsSubexpression **slot)
{
  *slot = (SdsSubexpression *)bufd_ptrs(tail_merge_pool, sizeof(**slot));
  return slot;
}
