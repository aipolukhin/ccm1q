/* Allocate one SdsSubexpressionReference in the block-local pool. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionReference **__cdecl allocate_subexpression_reference(SdsSubexpressionReference **slot);

extern unsigned int __cdecl bufd_ptrs(void *pool, int bytes);
extern void *ccm1q_ref_tail_merge_pool;

SdsSubexpressionReference **__cdecl allocate_subexpression_reference(SdsSubexpressionReference **slot)
{
  *slot = (SdsSubexpressionReference *)bufd_ptrs(ccm1q_ref_tail_merge_pool, sizeof(**slot));
  return slot;
}
