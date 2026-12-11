/* 004905df. Allocate through the compiler CRT and record its allocation error. */
#include "ccm1q_raw.h"

extern void *__cdecl lib_malloc(size_t size) __asm__("FUN_00498900");
extern int lib_errno __asm__("DAT_004b6530");
void *__cdecl checked_malloc(size_t size) __asm__("FUN_004905df");

void *__cdecl checked_malloc(size_t size)
{
    enum { CRT_ENOMEM = 12 };
    void *allocation = size ? lib_malloc(size) : nullptr;
    if (!allocation)
        lib_errno = CRT_ENOMEM;
    return allocation;
}
