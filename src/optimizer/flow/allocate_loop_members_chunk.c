#include "compiler_abi.h"
#include "flow_lists.h"
#include "memory_options.h"

extern SdsVirtualPool *member_pool;

SdsLoopMembers *allocate_loop_members_chunk(void)
{
  return (SdsLoopMembers *)bufd_ptrs(member_pool, sizeof(SdsLoopMembers));
}
