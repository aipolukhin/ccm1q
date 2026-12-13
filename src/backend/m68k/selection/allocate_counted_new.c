/* Allocate a new block and charge it to the shared allocation count. */
#include "compiler_abi.h"
extern void *__cdecl allocate_counted(const char *pool_tag, const char *allocation_tag,
                                       void *old_block, unsigned int old_size, size_t new_size);
void *__cdecl allocate_counted_new(const char *pool_tag, const char *allocation_tag,
                                  size_t byte_count);

void *__cdecl allocate_counted_new(const char *pool_tag, const char *allocation_tag, size_t byte_count)
{
    return allocate_counted(pool_tag, allocation_tag, 0, 0, byte_count);
}
