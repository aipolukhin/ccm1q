/* Select and delimit a flag in the source object dump. */
#include "compiler_abi.h"
extern const char *__cdecl print_dump_flag(FILE *, int, const char *, const char *);
const char *__cdecl print_object_dump_flag(FILE *, int, const char *, const char *);

const char *__cdecl print_object_dump_flag(FILE *stream, int selected, const char *separator, const char *name)
{
    return print_dump_flag(stream, selected, separator, name);
}
