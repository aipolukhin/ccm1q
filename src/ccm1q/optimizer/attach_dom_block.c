/* Attach the unplaced successor to the nearest ancestor that
 * dominates it, or add it as a new root, then visit its successors. */
#include "compiler_abi.h"
#include "dominator_links.h"
extern int __cdecl block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);
extern int dominator_root_tail;
extern int __cdecl build_dom_branch(SdsSourceFlowBlock *branch_root);
SdsSourceFlowBlock *__cdecl attach_dom_block(SdsSourceFlowBlock *first, SdsSourceFlowBlock *second);

SdsSourceFlowBlock *__cdecl attach_dom_block(
        SdsSourceFlowBlock *first,
        SdsSourceFlowBlock *second)
{
  SdsSourceFlowBlock *result;
  int tail_block;

  result = second;
  if ( !second->dominator_depth )
  {
    while ( first && !block_in_relation(first, second) )
      first = first->immediate_dominator;
    if ( first )
    {
      second->dominator_depth = first->dominator_depth + 1;
      second->immediate_dominator = first;
      second->next_dominator_sibling = first->first_dominator_child;
      second->first_dominator_child = 0;
      first->first_dominator_child = second;
    }
    else
    {
      tail_block = dominator_root_tail;
      second->dominator_depth = 1;
      second->immediate_dominator = 0;
      second->next_dominator_sibling = 0;
      ((SdsSourceFlowBlock *)tail_block)->next_dominator_sibling = second;
      dominator_root_tail = (int)second;
      second->first_dominator_child = 0;
    }
    return (SdsSourceFlowBlock *)build_dom_branch(second);
  }
  return result;
}
