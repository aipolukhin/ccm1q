/* Allocate a group of pool buffers with contiguous storage. */
#include "compiler_abi.h"
#include "memory_options.h"

extern void *__cdecl allocate_counted_new(const char *pool_tag, const char *allocation_tag, size_t byte_count);
extern char str_n_sets_buf_descrs[];
extern char str_n_sets_bufs[];
extern void __cdecl release_counted_block(int unused, void *block, int block_size);
extern char str_n_sets_buf_descrs_3[];
char **__cdecl allocate_set_buffers(SdsVirtualPool *pool, unsigned short group_index);

/* O(n) time for n buffers and O(1) temporary space besides the new group. */
char **__cdecl allocate_set_buffers(SdsVirtualPool *pool, unsigned short group_index)
{
    unsigned int buffer_count = pool->buffers_per_group;
    unsigned int buffer_bytes = pool->buffer_bytes;
    size_t descriptors_size = buffer_count * sizeof(char *);
    char **buffers = allocate_counted_new(&pool->tag, str_n_sets_buf_descrs, descriptors_size);
    if (!buffers)
        return 0;
    char *storage = allocate_counted_new(&pool->tag, str_n_sets_bufs, buffer_count * buffer_bytes);
    if (!storage)
    {
        release_counted_block((int)str_n_sets_buf_descrs_3, buffers, descriptors_size);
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
