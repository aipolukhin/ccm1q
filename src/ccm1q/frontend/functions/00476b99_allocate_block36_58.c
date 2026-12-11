/* 00476b99. Allocate one SdsSubexpressionCandidate in the block-local pool. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate **__cdecl allocate_block36_58(SdsSubexpressionCandidate **slot) __asm__("FUN_00476b99");

extern _DWORD __cdecl bufd_ptrs(void *pool, int bytes) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b58 __asm__("DAT_004a2b58");

SdsSubexpressionCandidate **__cdecl allocate_block36_58(SdsSubexpressionCandidate **slot)
{
  *slot = (SdsSubexpressionCandidate *)bufd_ptrs(ccm1q_ref_004a2b58, sizeof(**slot));
  return slot;
}
