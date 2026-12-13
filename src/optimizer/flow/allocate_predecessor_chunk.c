#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *predecessor_pool;

SdsSourceNeighborChunk **allocate_predecessor_chunk(SdsSourceNeighborChunk **output)
{
  *output = (SdsSourceNeighborChunk *)bufd_ptrs(predecessor_pool, sizeof(**output));
  return output;
}
