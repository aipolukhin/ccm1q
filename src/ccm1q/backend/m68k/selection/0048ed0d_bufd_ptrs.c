/* 0048ed0d. Allocate a four-byte-aligned span from a virtual pool. */
#include "ccm1q_raw.h"
#include "memory_options.h"

extern void *__cdecl allocate_counted(const char *pool_tag, const char *allocation_tag,
                                        void *old_block, unsigned int old_size, size_t new_size) __asm__("FUN_0048e9b9");
extern char str_bufd_ptrs_2[] __asm__("s_bufd_ptrs_-_2_004b53dc");
extern char **__cdecl allocate_set_buffers(SdsVirtualPool *pool, unsigned short group_index) __asm__("FUN_0048ebf0");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char str_empty_004b53ec[] __asm__("s_(%c)_004b53ec");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char str_virtual_space_reached_max_siz[] __asm__("s_%s_virtual_space_reached_max_siz_004b53f8");
extern char ccm1q_ref_004b53f4[4] __asm__("DAT_004b53f4");
extern char ccm1q_ref_004b5430[] __asm__("DAT_004b5430");
extern char __cdecl report_virtual_memory_failure(void) __asm__("FUN_00418e6f");
int __cdecl bufd_ptrs(char *pool_address, __int16 requested_bytes) __asm__("FUN_0048ed0d");

int __cdecl bufd_ptrs(char *pool_address, __int16 requested_bytes)
{
    SdsVirtualPool *pool = (SdsVirtualPool *)pool_address;
    unsigned short rounded_bytes = (requested_bytes + 3) & 0xfffc;
    unsigned short new_end = rounded_bytes + pool->used_bytes;
    if (new_end > pool->buffer_bytes)
    {
        unsigned char next_buffer = pool->current_buffer + 1;
        new_end = rounded_bytes;
        if (rounded_bytes > pool->buffer_bytes)
            goto pool_limit;

        if (next_buffer <= (int)pool->buffers_per_group - 1)
        {
            pool->used_bytes = 0;
            pool->current_buffer = next_buffer;
            ++pool->current_slot;
        }
        else
        {
            unsigned short next_group = pool->current_group + 1;
            if (pool->current_group == 0xffff || (pool->group_limit_mask & next_group))
                goto pool_limit;

            pool->used_bytes = 0;
            pool->current_buffer = 0;
            pool->current_group = next_group;
            if (pool->allocated_groups <= next_group)
            {
                if (pool->group_capacity == pool->allocated_groups)
                {
                    unsigned short old_capacity = pool->group_capacity;
                    unsigned short new_capacity = 2 * old_capacity;
                    if (new_capacity <= 0x4000u)
                    {
                        char ***larger_table = allocate_counted(&pool->tag, str_bufd_ptrs_2, pool->groups,
                            sizeof(char **) * old_capacity, sizeof(char **) * new_capacity);
                        if (larger_table)
                        {
                            pool->groups = larger_table;
                            pool->group_capacity = new_capacity;
                        }
                    }
                }
                if (pool->group_capacity > pool->allocated_groups
                    && allocate_set_buffers(pool, pool->allocated_groups))
                    ++pool->allocated_groups;
            }
            if (pool->allocated_groups <= next_group)
            {
                lib_sprintf(&diagnostic_message, str_empty_004b53ec, pool->tag);
                char *message_end = lib_strchr(&diagnostic_message, 0);
                lib_sprintf(message_end, str_virtual_space_reached_max_siz, ccm1q_ref_004b53f4);
                message_end = lib_strchr(&diagnostic_message, 0);
                lib_sprintf(message_end, ccm1q_ref_004b5430);
                report_virtual_memory_failure();
            }
            else
                pool->current_slot = pool->groups[next_group];
        }
    }

    char *span = *pool->current_slot + pool->used_bytes;
    pool->used_bytes = new_end;
    return (int)span;

pool_limit:
    /* The native cdecl call supplies the pool even to handlers that take no arguments. */
    ((void (__cdecl *)(char *))pool->on_limit)(pool_address);
    return 0;
}
