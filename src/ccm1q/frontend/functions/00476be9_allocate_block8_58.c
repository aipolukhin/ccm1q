/* 00476be9. Allocate one SdsSubexpressionReference in the block-local pool. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionReference **__cdecl allocate_block8_58(SdsSubexpressionReference **slot) __asm__("FUN_00476be9");

extern _DWORD __cdecl bufd_ptrs(void *pool, int bytes) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b58 __asm__("DAT_004a2b58");

SdsSubexpressionReference **__cdecl allocate_block8_58(SdsSubexpressionReference **slot)
{
  *slot = (SdsSubexpressionReference *)bufd_ptrs(ccm1q_ref_004a2b58, sizeof(**slot));
  return slot;
}
