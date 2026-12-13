#include "compiler_abi.h"
#include "flow_lists.h"

int loops_share_entry(const SdsLoopRecord *first, const SdsLoopRecord *second)
{
  return first->entry_block == second->entry_block;
}
