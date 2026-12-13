#include "compiler_abi.h"
#include "goto_labels.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;

SdsGotoLabel *allocate_label_record(void)
{
  return (SdsGotoLabel *)bufd_ptrs(block_part_pool, sizeof(SdsGotoLabel));
}
