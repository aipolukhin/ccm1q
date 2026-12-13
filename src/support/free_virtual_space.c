#include "compiler_abi.h"
#include "memory_options.h"

void release_counted_block(int tag, void *block, int byte_count);
extern char str_buffers[];
extern char str_buf_descrs[];
extern char str_buf_descr_ptrs[];
extern char str_virtual_space_3[];

void free_virtual_space(SdsVirtualPool *pool)
{
  if (!pool)
    return;

  if (pool->groups) {
    for (unsigned int index = pool->allocated_groups; index; --index) {
      char **buffers = pool->groups[index - 1];
      release_counted_block((int)str_buffers, buffers[0], pool->buffer_bytes * pool->buffers_per_group);
      release_counted_block((int)str_buf_descrs, buffers, sizeof(*buffers) * pool->buffers_per_group);
    }
    release_counted_block((int)str_buf_descr_ptrs, pool->groups, sizeof(*pool->groups) * pool->group_capacity);
  }
  release_counted_block((int)str_virtual_space_3, pool, sizeof(*pool));
}
