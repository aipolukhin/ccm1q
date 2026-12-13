/* Render the load point index or the original eight-space field. */
#include "compiler_abi.h"
extern int lib_sprintf(char *, const char *, ...);
const char *__cdecl format_load_point_index(unsigned int, char *);

const char *__cdecl format_load_point_index(unsigned int index, char *buffer)
{
    if (index == (unsigned int)-1)
        return "        ";
    lib_sprintf(buffer, "    %4u", index);
    return buffer;
}
