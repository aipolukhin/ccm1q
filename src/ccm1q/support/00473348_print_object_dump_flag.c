/* 00473348. Select and delimit a flag in the source object dump. */
#include "ccm1q_raw.h"
extern const char *__cdecl print_dump_flag(FILE *, int, const char *, const char *) __asm__("FUN_00472af2");
const char *__cdecl print_object_dump_flag(FILE *, int, const char *, const char *) __asm__("FUN_00473348");

const char *__cdecl print_object_dump_flag(FILE *stream, int selected, const char *separator, const char *name)
{
    return print_dump_flag(stream, selected, separator, name);
}
