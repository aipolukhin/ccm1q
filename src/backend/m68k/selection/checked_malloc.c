/* Allocate through the compiler CRT and record its allocation error. */
#include "compiler_abi.h"

extern void *__cdecl lib_malloc(size_t size);
extern int lib_errno;
void *__cdecl checked_malloc(size_t size);

void *__cdecl checked_malloc(size_t size)
{
    enum { CRT_ENOMEM = 12 };
    void *allocation = size ? lib_malloc(size) : 0;
    if (!allocation)
        lib_errno = CRT_ENOMEM;
    return allocation;
}
