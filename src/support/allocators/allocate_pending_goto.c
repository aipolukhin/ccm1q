#include "compiler_abi.h"
#include "goto_labels.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;

SdsPendingGoto *allocate_pending_goto(void)
{
  return (SdsPendingGoto *)bufd_ptrs(block_part_pool, sizeof(SdsPendingGoto));
}
