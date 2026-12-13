#include "compiler_abi.h"
#include "memory_options.h"
#include "tail_merging.h"

extern SdsVirtualPool *tail_merge_pool;

SdsTailMergeGroup *allocate_tail_merge_group(void)
{
  return (SdsTailMergeGroup *)bufd_ptrs(tail_merge_pool, sizeof(SdsTailMergeGroup));
}
