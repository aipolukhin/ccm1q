#include "compiler_abi.h"
#include "tail_merging.h"

void insert_tail_match(SdsTailMergeGroup *group, SdsTailMatch *match)
{
  SdsTailMatch **link = &group->matches;
  while ( *link && ((*link)->action_count < match->action_count
    || ((*link)->action_count == match->action_count
     && (*link)->first.block_number <= match->first.block_number)) )
    link = &(*link)->next;

  match->next = *link;
  *link = match;
}
