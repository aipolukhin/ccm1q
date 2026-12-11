/* 0043a883 block_in_relation (READ: bv_test of the second block's relation mask at the first's relation index) */
#include "ccm1q_raw.h"
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
int __cdecl block_in_relation(const SdsSourceFlowBlockCandidate *first, const SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a883");

int __cdecl block_in_relation(const SdsSourceFlowBlockCandidate *first, const SdsSourceFlowBlockCandidate *second)
{
  return bv_test(&second->relation_mask_5c->next, first->relation_index_3c);
}
