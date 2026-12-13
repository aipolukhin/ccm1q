#include "compiler_abi.h"
#include "memory_options.h"
#include "tail_merging.h"

extern SdsVirtualPool *tail_merge_pool;

SdsTailMatch *allocate_tail_match(void)
{
  return (SdsTailMatch *)bufd_ptrs(tail_merge_pool, sizeof(SdsTailMatch));
}
