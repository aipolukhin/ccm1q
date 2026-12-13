/* Allocate one SdsSubexpression in the block-local pool. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpression **__cdecl allocate_subexpression(SdsSubexpression **slot);

extern unsigned int __cdecl bufd_ptrs(void *pool, int bytes);
extern void *ccm1q_ref_tail_merge_pool;

SdsSubexpression **__cdecl allocate_subexpression(SdsSubexpression **slot)
{
  *slot = (SdsSubexpression *)bufd_ptrs(ccm1q_ref_tail_merge_pool, sizeof(**slot));
  return slot;
}
