/* 00476bc1. Allocate one SdsSubexpressionOccurrence in the block-local pool. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionOccurrence **__cdecl allocate_block20_58(SdsSubexpressionOccurrence **slot) __asm__("FUN_00476bc1");

extern _DWORD __cdecl bufd_ptrs(void *pool, int bytes) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b58 __asm__("DAT_004a2b58");

SdsSubexpressionOccurrence **__cdecl allocate_block20_58(SdsSubexpressionOccurrence **slot)
{
  *slot = (SdsSubexpressionOccurrence *)bufd_ptrs(ccm1q_ref_004a2b58, sizeof(**slot));
  return slot;
}
