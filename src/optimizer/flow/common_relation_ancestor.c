#include "compiler_abi.h"
extern int __cdecl block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);
extern SdsSourceFlowBlock *dominator_root_head;
SdsSourceFlowBlock *__cdecl common_relation_ancestor(SdsSourceFlowBlock *first, SdsSourceFlowBlock *second);

SdsSourceFlowBlock *__cdecl common_relation_ancestor(
        SdsSourceFlowBlock *first,
        SdsSourceFlowBlock *second)
{
  SdsSourceFlowBlock *later_block;

  if ( second->dominator_depth < first->dominator_depth )
  {
    later_block = first;
    first = second;
    second = later_block;
  }
  while ( first && !block_in_relation(first, second) )
    first = first->immediate_dominator;
  if ( !first )
    return dominator_root_head;
  return first;
}
