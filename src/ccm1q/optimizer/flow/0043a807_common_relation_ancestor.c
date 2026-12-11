/* 0043a807 common_relation_ancestor (READ: the first ancestor in relation with the other block) */
#include "ccm1q_raw.h"
extern int __cdecl block_in_relation(const SdsSourceFlowBlockCandidate *first, const SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a883");
extern SdsSourceFlowBlockCandidate *dominator_root_head __asm__("DAT_004bd6f0");
SdsSourceFlowBlockCandidate *__cdecl common_relation_ancestor(SdsSourceFlowBlockCandidate *first, SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a807");

SdsSourceFlowBlockCandidate *__cdecl common_relation_ancestor(
        SdsSourceFlowBlockCandidate *first,
        SdsSourceFlowBlockCandidate *second)
{
  SdsSourceFlowBlockCandidate *later_block; // [esp+Ch] [ebp-4h]

  if ( second->signed_relation_order_58 < first->signed_relation_order_58 )
  {
    later_block = first;
    first = second;
    second = later_block;
  }
  while ( first && !block_in_relation(first, second) )
    first = first->ancestor_4c;
  if ( !first )
    return dominator_root_head;
  return first;
}
