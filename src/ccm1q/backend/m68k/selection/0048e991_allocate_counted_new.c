/* 0048e991. Allocate a new block and charge it to the shared allocation count. */
#include "ccm1q_raw.h"
extern void *__cdecl allocate_counted(const char *pool_tag, const char *allocation_tag,
                                       void *old_block, unsigned int old_size, size_t new_size) __asm__("FUN_0048e9b9");
void *__cdecl allocate_counted_new(const char *pool_tag, const char *allocation_tag,
                                  size_t byte_count) __asm__("FUN_0048e991");

void *__cdecl allocate_counted_new(const char *pool_tag, const char *allocation_tag, size_t byte_count)
{
    return allocate_counted(pool_tag, allocation_tag, nullptr, 0, byte_count);
}
