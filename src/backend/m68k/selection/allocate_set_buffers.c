/* Allocate a group of pool buffers with contiguous storage. */
#include "compiler_abi.h"
#include "memory_options.h"

void *allocate_counted_new(const char *pool_tag, size_t byte_count);
extern char str_n_sets_buf_descrs[];
void release_counted_block(void *block, int block_size);
char **allocate_set_buffers(SdsVirtualPool *pool, unsigned short group_index);

/* O(n) time for n buffers and O(1) temporary space besides the new group. */
char **allocate_set_buffers(SdsVirtualPool *pool, unsigned short group_index)
{
    unsigned int buffer_count = pool->buffers_per_group;
    unsigned int buffer_bytes = pool->buffer_bytes;
    size_t descriptors_size = buffer_count * sizeof(char *);
    char **buffers = allocate_counted_new(&pool->tag, descriptors_size);
    if (!buffers)
        return 0;
    char *storage = allocate_counted_new(&pool->tag, buffer_count * buffer_bytes);
    if (!storage)
    {
        release_counted_block(buffers, descriptors_size);
        return 0;
    }

    for (unsigned int index = 0; index < buffer_count; ++index)
    {
        buffers[index] = storage;
        storage += buffer_bytes;
    }
    pool->groups[group_index] = buffers;
    return buffers;
}
