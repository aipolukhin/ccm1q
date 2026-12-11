/* 00474385. Render the load point index or the original eight-space field. */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *, const char *, ...) __asm__("_sprintf");
const char *__cdecl format_load_point_index(unsigned int, char *) __asm__("FUN_00474385");

const char *__cdecl format_load_point_index(unsigned int index, char *buffer)
{
    if (index == (unsigned int)-1)
        return "        ";
    lib_sprintf(buffer, "    %4u", index);
    return buffer;
}
