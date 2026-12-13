#include "compiler_abi.h"

unsigned int bufd_ptrs(void *, int);
extern void *predecessor_pool;

SdsSourceNeighborChunk **allocate_predecessor_chunk(SdsSourceNeighborChunk **output)
{
  *output = (SdsSourceNeighborChunk *)bufd_ptrs(predecessor_pool, sizeof(**output));
  return output;
}
