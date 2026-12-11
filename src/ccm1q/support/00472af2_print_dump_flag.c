/* 00472af2. Print a selected flag and supply the separator for the next one. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
const char *__cdecl print_dump_flag(FILE *, int, const char *, const char *) __asm__("FUN_00472af2");

const char *__cdecl print_dump_flag(FILE *stream, int selected, const char *separator, const char *name)
{
    if (!selected)
        return separator;
    lib_fprintf(stream, "%s%s", separator, name);
    return "|";
}
