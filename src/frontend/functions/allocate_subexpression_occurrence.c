/* Allocate one SdsSubexpressionOccurrence in the block-local pool. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionOccurrence **allocate_subexpression_occurrence(SdsSubexpressionOccurrence **slot);

extern unsigned int bufd_ptrs(void *pool, int bytes);
extern void *ccm1q_ref_tail_merge_pool;

SdsSubexpressionOccurrence **allocate_subexpression_occurrence(SdsSubexpressionOccurrence **slot)
{
  *slot = (SdsSubexpressionOccurrence *)bufd_ptrs(ccm1q_ref_tail_merge_pool, sizeof(**slot));
  return slot;
}
