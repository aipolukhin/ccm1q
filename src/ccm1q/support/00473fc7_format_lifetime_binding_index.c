/* 00473fc7. Render a lifetime binding index, leaving -1 blank. */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *, const char *, ...) __asm__("_sprintf");
char *__cdecl format_lifetime_binding_index(int, char *) __asm__("FUN_00473fc7");

char *__cdecl format_lifetime_binding_index(int index, char *buffer)
{
    if (index == -1)
        lib_sprintf(buffer, "%7s", " ");
    else
        lib_sprintf(buffer, "%7ld", (long)index);
    return buffer;
}
