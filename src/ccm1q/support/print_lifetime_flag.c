/* Print an active lifetime flag and return the next separator. */
#include "compiler_abi.h"
extern int lib_printf(const char *, ...);
const char *__cdecl print_lifetime_flag(const char *, const char *);

const char *__cdecl print_lifetime_flag(const char *separator, const char *name)
{
    lib_printf("%s%s", separator, name);
    return "|";
}
