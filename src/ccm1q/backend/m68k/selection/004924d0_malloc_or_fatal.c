/* 004924d0. Report the CRT allocation error when a required allocation fails. */
#include "ccm1q_raw.h"

extern void *__cdecl checked_malloc(size_t size) __asm__("FUN_004905df");
extern char report_stream_failure(void) __asm__("FUN_00494560");
void *__cdecl malloc_or_fatal(size_t size) __asm__("FUN_004924d0");

void *__cdecl malloc_or_fatal(size_t size)
{
    void *allocation = checked_malloc(size);
    if (!allocation)
        report_stream_failure();
    return allocation;
}
