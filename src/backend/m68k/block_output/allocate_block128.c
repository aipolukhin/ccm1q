#include "compiler_abi.h"
#include "memory_options.h"
#include "switch_strategy.h"

extern SdsVirtualPool *block_part_pool;

SdsSwitchCaseChunk **allocate_block128(SdsSwitchCaseChunk **allocation_out)
{
  *allocation_out = (SdsSwitchCaseChunk *)bufd_ptrs(block_part_pool, SDS_SWITCH_CASE_CHUNK_BYTES);
  return allocation_out;
}
