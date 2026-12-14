/* Allocate 32 bytes from the object reference pool and return the output slot. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *object_reference_pool;
SdsSourceOwnerIndexChunk *allocate_related_index_chunk(void)
{
  return (SdsSourceOwnerIndexChunk *)bufd_ptrs(object_reference_pool, sizeof(SdsSourceOwnerIndexChunk));
}
