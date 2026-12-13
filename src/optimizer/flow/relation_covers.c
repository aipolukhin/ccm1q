#include "compiler_abi.h"
#include "flow_lists.h"

extern SdsLoopRecord *current_invariant_loop;
int block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);

int relation_covers(SdsSourceFlowBlock *first)
{
  const SdsLoopRecord *loop = current_invariant_loop;
  if ( (loop->entry_flags & SDS_LOOP_MEMBER_HAS_EXIT)
    && !block_in_relation(first, loop->entry_block) )
    return 0;

  for ( const SdsLoopMembers *members = loop->members; members; members = members->next )
    for ( unsigned int index = 0; index < members->count; ++index )
      if ( (members->flags[index] & SDS_LOOP_MEMBER_HAS_EXIT)
        && !block_in_relation(first, members->blocks[index]) )
        return 0;

  return 1;
}
