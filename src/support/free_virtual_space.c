#include "compiler_abi.h"
#include "memory_options.h"

void release_counted_block(void *block, int byte_count);

void free_virtual_space(SdsVirtualPool *pool)
{
  if (!pool)
    return;

  if (pool->groups) {
    for (unsigned int index = pool->allocated_groups; index; --index) {
      char **buffers = pool->groups[index - 1];
      release_counted_block(buffers[0], pool->buffer_bytes * pool->buffers_per_group);
      release_counted_block(buffers, sizeof(*buffers) * pool->buffers_per_group);
    }
    release_counted_block(pool->groups, sizeof(*pool->groups) * pool->group_capacity);
  }
  release_counted_block(pool, sizeof(*pool));
}
