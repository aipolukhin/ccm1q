/* 0048e590. Open a virtual pool and allocate the initial buffer groups. */
#include "ccm1q_raw.h"
#include "memory_options.h"
extern int next_pool_tag __asm__("DAT_004b52c0");
extern size_t allocation_reserve_size __asm__("DAT_004b5da8");
extern void *__cdecl allocate_counted_new(const char *pool_tag, const char *allocation_tag, size_t byte_count) __asm__("FUN_0048e991");
extern char str_virtual_space_004b52c4[] __asm__("s_virtual_space_004b52c4");
extern char __cdecl report_virtual_pool_memory_failure(const char *pool_tag) __asm__("FUN_0048eb88");
extern int *__cdecl power_of_two(int) __asm__("FUN_0048ff80");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char str_empty_004b52d4[] __asm__("s_(%c)_004b52d4");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char str_vopen_blksz[] __asm__("s_vopen_blksz_004b52e0");
extern _UNKNOWN ccm1q_ref_004b52dc __asm__("DAT_004b52dc");
extern char ccm1q_ref_004b52ec[] __asm__("DAT_004b52ec");
extern char __cdecl report_virtual_memory_failure(void) __asm__("FUN_00418e6f");
extern char str_empty_004b52f0[] __asm__("s_(%c)_004b52f0");
extern char str_vopen_bufs_per_set[] __asm__("s_vopen_bufs_per_set_004b52fc");
extern _UNKNOWN ccm1q_ref_004b52f8 __asm__("DAT_004b52f8");
extern char ccm1q_ref_004b5310[] __asm__("DAT_004b5310");
extern char str_empty_004b5314[] __asm__("s_(%c)_004b5314");
extern char str_vopen_n_sets[] __asm__("s_vopen_n_sets_004b5320");
extern _UNKNOWN ccm1q_ref_004b531c __asm__("DAT_004b531c");
extern char ccm1q_ref_004b5330[] __asm__("DAT_004b5330");
extern char str_bufd_ptrs[] __asm__("s_bufd_ptrs_004b5334");
extern char **__cdecl allocate_set_buffers(SdsVirtualPool *pool, unsigned short group_index) __asm__("FUN_0048ebf0");
char *__cdecl vopen(const SdsVirtualPoolOptions *options, SdsVirtualPoolLimitHandler on_limit) __asm__("FUN_0048e590");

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

    SdsVirtualPool *pool = allocate_counted_new(nullptr, str_virtual_space_004b52c4, sizeof(*pool));
    if (!pool)
        report_virtual_pool_memory_failure(nullptr);
    pool->tag = next_pool_tag++;
    pool->flags_01 = 0;
    pool->on_limit = on_limit;

    const int *buffer_power = power_of_two(options->block_size);
    if (buffer_power[0] || buffer_power[1] || buffer_power[2] < 4 || buffer_power[2] > 0x4000)
    {
        lib_sprintf(&diagnostic_message, str_empty_004b52d4, pool->tag);
        char *message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, str_vopen_blksz, &ccm1q_ref_004b52dc);
        message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, ccm1q_ref_004b52ec);
        report_virtual_memory_failure();
    }
    pool->buffer_bytes = buffer_power[2];
    pool->buffer_shift = (unsigned char)buffer_power[3];

    const int *capacity_power = power_of_two(options->buffers_per_set);
    if (capacity_power[0] || capacity_power[1] || capacity_power[2] < 2 || capacity_power[2] > 0x4000)
    {
        lib_sprintf(&diagnostic_message, str_empty_004b52f0, pool->tag);
        char *message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, str_vopen_bufs_per_set, &ccm1q_ref_004b52f8);
        message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, ccm1q_ref_004b5310);
        report_virtual_memory_failure();
    }
    unsigned short initial_groups = capacity_power[2];
    pool->group_capacity = initial_groups;
    pool->buffers_per_group = buffers_per_group;

    const int *group_power = power_of_two(pool->buffers_per_group);
    if (group_power[0] || group_power[2] < 2 || group_power[2] > 64)
    {
        lib_sprintf(&diagnostic_message, str_empty_004b5314, pool->tag);
        char *message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, str_vopen_n_sets, &ccm1q_ref_004b531c);
        message_end = lib_strchr(&diagnostic_message, 0);
        lib_sprintf(message_end, ccm1q_ref_004b5330);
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
