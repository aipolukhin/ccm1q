/* Render a lifetime binding index, leaving -1 blank. */
#include "compiler_abi.h"
extern int lib_sprintf(char *, const char *, ...);
char *__cdecl format_lifetime_binding_index(int, char *);

char *__cdecl format_lifetime_binding_index(int index, char *buffer)
{
    if (index == -1)
        lib_sprintf(buffer, "%7s", " ");
    else
        lib_sprintf(buffer, "%7ld", (long)index);
    return buffer;
}
