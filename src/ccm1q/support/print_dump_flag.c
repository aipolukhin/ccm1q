/* Print a selected flag and supply the separator for the next one. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
const char *__cdecl print_dump_flag(FILE *, int, const char *, const char *);

const char *__cdecl print_dump_flag(FILE *stream, int selected, const char *separator, const char *name)
{
    if (!selected)
        return separator;
    lib_fprintf(stream, "%s%s", separator, name);
    return "|";
}
