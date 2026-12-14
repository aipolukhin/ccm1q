#include "compiler_abi.h"
#include "memory_options.h"
#include "statement_allocation.h"

extern SdsVirtualPool *block_part_pool;

SdsSavedStackPop *allocate_saved_stack_pop(void)
{
  return (SdsSavedStackPop *)bufd_ptrs(block_part_pool, sizeof(SdsSavedStackPop));
}
