/* Open a virtual pool and allocate the initial buffer groups. */
#include "compiler_abi.h"
#include "memory_options.h"
extern int next_pool_tag;
extern size_t allocation_reserve_size;
extern void *__cdecl allocate_counted_new(const char *pool_tag, const char *allocation_tag, size_t byte_count);
extern char str_virtual_space[];
extern char __cdecl report_virtual_pool_memory_failure(const char *pool_tag);
extern int *__cdecl power_of_two(int);
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char str_empty_26[];
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char str_vopen_blksz[];
extern char bad_pool_buffer_size_context;
extern char bad_pool_buffer_size_line_end[];
extern char __cdecl report_virtual_memory_failure(void);
extern char str_empty_28[];
extern char str_vopen_bufs_per_set[];
extern char bad_pool_buffers_per_set_context;
extern char bad_pool_capacity_line_end[];
extern char str_empty_30[];
extern char str_vopen_n_sets[];
extern char bad_pool_set_count_context;
extern char bad_pool_group_power_line_end[];
extern char str_bufd_ptrs[];
extern char **__cdecl allocate_set_buffers(SdsVirtualPool *pool, unsigned short group_index);
char *__cdecl vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit);

/* Time and new storage are proportional to the initial number of buffers and groups. */
char *__cdecl vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit)
{
    unsigned char buffers_per_group = options->set_count;
    if (!next_pool_tag)
    {
        next_pool_tag = 'a';
        if (!allocation_reserve_size)
            allocation_reserve_size = 0x8000;
    }

    SdsVirtualPool *pool = allocate_counted_new(0, str_virtual_space, sizeof(*pool));
    if (!pool)
        report_virtual_pool_memory_failure(0);
    pool->tag = next_pool_tag++;
    pool->pool_flags = 0;
    pool->on_limit = on_limit;

    const int *buffer_power = power_of_two(options->block_size);
    if (buffer_power[0] || buffer_power[1] || buffer_power[2] < 4 || buffer_power[2] > 0x4000)
    {
        lib_sprintf(&diagnostic_message, str_empty_26, pool->tag);
        char *message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, str_vopen_blksz, &bad_pool_buffer_size_context);
        message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, bad_pool_buffer_size_line_end);
        report_virtual_memory_failure();
    }
    pool->buffer_bytes = buffer_power[2];
    pool->buffer_shift = (unsigned char)buffer_power[3];

    const int *capacity_power = power_of_two(options->buffers_per_set);
    if (capacity_power[0] || capacity_power[1] || capacity_power[2] < 2 || capacity_power[2] > 0x4000)
    {
        lib_sprintf(&diagnostic_message, str_empty_28, pool->tag);
        char *message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, str_vopen_bufs_per_set, &bad_pool_buffers_per_set_context);
        message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, bad_pool_capacity_line_end);
        report_virtual_memory_failure();
    }
    unsigned short initial_groups = capacity_power[2];
    pool->group_capacity = initial_groups;
    pool->buffers_per_group = buffers_per_group;

    const int *group_power = power_of_two(pool->buffers_per_group);
    if (group_power[0] || group_power[2] < 2 || group_power[2] > 64)
    {
        lib_sprintf(&diagnostic_message, str_empty_30, pool->tag);
        char *message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, str_vopen_n_sets, &bad_pool_set_count_context);
        message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, bad_pool_group_power_line_end);
        report_virtual_memory_failure();
    }
    /* The group check uses the rounded power even for an inexact buffer count. */
    unsigned int buffer_index_bits = (unsigned char)group_power[3];
    pool->group_shift = pool->buffer_shift + buffer_index_bits;
    pool->buffer_index_mask = (1u << buffer_index_bits) - 1;
    pool->buffer_offset_mask = (1u << pool->buffer_shift) - 1;
    unsigned int group_bits = 31u - pool->group_shift;
    pool->group_limit_mask = group_bits >= 16 ? 0 : 0xffffu << group_bits;

    pool->groups = allocate_counted_new(&pool->tag, str_bufd_ptrs, sizeof(char **) * initial_groups);
    if (!pool->groups)
        report_virtual_pool_memory_failure(&pool->tag);
    for (unsigned short group = 0; group < initial_groups; ++group)
    {
        if (!allocate_set_buffers(pool, group))
            report_virtual_pool_memory_failure(&pool->tag);
    }
    pool->allocated_groups = initial_groups;
    pool->used_bytes = 0;
    pool->current_buffer = 0;
    pool->current_group = 0;
    pool->current_slot = pool->groups[0];
    pool->cursor_flags = 0;
    return (char *)pool;
}
