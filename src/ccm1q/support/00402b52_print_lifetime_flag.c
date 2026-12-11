/* 00402b52. Print an active lifetime flag and return the next separator. */
#include "ccm1q_raw.h"
extern int lib_printf(const char *, ...) __asm__("FID_conflict:_wprintf");
const char *__cdecl print_lifetime_flag(const char *, const char *) __asm__("FUN_00402b52");

const char *__cdecl print_lifetime_flag(const char *separator, const char *name)
{
    lib_printf("%s%s", separator, name);
    return "|";
}
