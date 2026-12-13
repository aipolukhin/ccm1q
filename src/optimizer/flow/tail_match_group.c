#include "compiler_abi.h"
#include "tail_merging.h"

extern SdsTailMergeGroup *tail_match_groups;

SdsTailMergeGroup *tail_match_group(SdsSourceFlowBlock *target)
{
  for ( SdsTailMergeGroup *group = tail_match_groups; group; group = group->next )
    if ( group->target == target )
      return group;

  SdsTailMergeGroup **link = &tail_match_groups;
  while ( *link && (*link)->target->block_number > target->block_number )
    link = &(*link)->next;

  SdsTailMergeGroup *group = allocate_tail_merge_group();
  group->target = target;
  group->matches = 0;
  group->next = *link;
  *link = group;
  return group;
}
