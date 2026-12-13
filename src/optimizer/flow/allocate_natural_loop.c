#include "compiler_abi.h"
#include "flow_lists.h"
#include "memory_options.h"

extern SdsVirtualPool *loop_pool;

SdsLoopRecord *allocate_natural_loop(void)
{
  return (SdsLoopRecord *)bufd_ptrs(loop_pool, sizeof(SdsLoopRecord));
}
