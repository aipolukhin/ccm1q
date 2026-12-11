/* 0043a70f. Attach the unplaced successor to the nearest ancestor that
 * dominates it, or add it as a new root, then visit its successors. */
#include "ccm1q_raw.h"
#include "dominator_links.h"
extern int __cdecl block_in_relation(const SdsSourceFlowBlockCandidate *first, const SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a883");
extern int dominator_root_tail __asm__("DAT_004b81c8");
extern int __cdecl build_dom_branch(SdsSourceFlowBlockCandidate *branch_root) __asm__("FUN_0043a5b6");
SdsSourceFlowBlockCandidate *__cdecl attach_dom_block(SdsSourceFlowBlockCandidate *first, SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a70f");

SdsSourceFlowBlockCandidate *__cdecl attach_dom_block(
        SdsSourceFlowBlockCandidate *first,
        SdsSourceFlowBlockCandidate *second)
{
  SdsSourceFlowBlockCandidate *result; // eax
  int tail_block; // [esp+Ch] [ebp-8h]

  result = second;
  if ( !second->signed_relation_order_58 )
  {
    while ( first && !block_in_relation(first, second) )
      first = first->ancestor_4c;
    if ( first )
    {
      second->signed_relation_order_58 = first->signed_relation_order_58 + 1;
      second->ancestor_4c = first;
      *dominator_next_sibling_slot(second) = *dominator_first_child_slot(first);
      *dominator_first_child_slot(second) = 0;
      *dominator_first_child_slot(first) = (unsigned int)second;
    }
    else
    {
      tail_block = dominator_root_tail;
      second->signed_relation_order_58 = 1;
      second->ancestor_4c = nullptr;
      *dominator_next_sibling_slot(second) = 0;
      *dominator_next_sibling_slot((SdsSourceFlowBlockCandidate *)tail_block) = (unsigned int)second;
      dominator_root_tail = (int)second;
      *dominator_first_child_slot(second) = 0;
    }
    return (SdsSourceFlowBlockCandidate *)build_dom_branch(second);
  }
  return result;
}
